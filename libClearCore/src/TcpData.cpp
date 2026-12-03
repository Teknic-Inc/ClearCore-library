/*
 * Copyright (c) 2026 Teknic, Inc.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include "EthernetTcp.h"

namespace ClearCore {

EthernetTcp::TcpData::TcpData(TcpData* data) {
    if (data == nullptr) {
        m_data = nullptr;
        m_refs = nullptr;
    }
    else {
        m_data = data->m_data;
        m_refs = data->m_refs;
        update();
    }
}

EthernetTcp::TcpData::TcpData() {
    m_data = nullptr;
    m_refs = nullptr;
}

EthernetTcp::TcpData::~TcpData() {
    release();
}

EthernetTcp::TcpData::TcpData(const TcpData& data) {
    m_data = data.m_data;
    m_refs = data.m_refs;
    update();
}

void EthernetTcp::TcpData::operator=(nullptr_t) {
    release();
}

void EthernetTcp::TcpData::operator=(TcpData data) {
    if (m_data == data.m_data) {
        return;
    }
    release();
    m_data = data.m_data;
    m_refs = data.m_refs;
    update();
}

EthernetTcp::TcpData::TcpDataState* EthernetTcp::TcpData::operator->() const {
    return m_data;
}

EthernetTcp::TcpData::TcpDataState& EthernetTcp::TcpData::operator*() const {
    return *m_data;
}

bool EthernetTcp::TcpData::operator==(const TcpData& data) const {
    return (m_data == data.m_data && m_refs == data.m_refs);
}

bool EthernetTcp::TcpData::operator!=(const TcpData& data) const {
    return !operator==(data);
}

bool EthernetTcp::TcpData::operator==(const nullptr_t) const {
    return (m_data == nullptr || m_refs == nullptr);
}

bool EthernetTcp::TcpData::operator!=(const nullptr_t) const {
    return !operator==(nullptr);
}

EthernetTcp::TcpData::TcpDataState* EthernetTcp::TcpData::get() const {
    return m_data;
}

void EthernetTcp::TcpData::release() {
    if (m_refs != nullptr && *m_refs != 0) {
        (*m_refs)--;
    }
    if (m_refs == nullptr || *m_refs == 0) {
        if (m_data != nullptr) {
            if (m_data->pcb) {
                TcpClose(m_data->pcb, m_data);
            }
        }
        free(m_data);
        free(m_refs);
    }
    m_data = nullptr;
    m_refs = nullptr;
}

void EthernetTcp::TcpData::alloc() {
    release();
    m_data = static_cast<TcpDataState*>(calloc(1, sizeof(TcpDataState)));
    m_refs = static_cast<size_t*>(calloc(1, sizeof(size_t)));
    update();
}

void EthernetTcp::TcpData::update() {
    if (m_data != nullptr && m_refs != nullptr) {
        (*m_refs)++;
    }
}

}
