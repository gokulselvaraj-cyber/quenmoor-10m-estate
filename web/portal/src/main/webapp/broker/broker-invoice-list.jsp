<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-invoice-list: broker invoice ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Invoice" />
</jsp:include>
<div class="qnm-page qnm-broker-invoice">
  <h1>Broker Invoice</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Invoice no</th>
      <th>Broker ref</th>
      <th>Updated ts</th>
      <th>Effective date</th>
      <th>Priority</th>
      <th>Currency code</th>
      <th>Gross amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerInvoiceList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.invoiceNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${brokerInvoice.updatedTs == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInvoice.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInvoice.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-invoice.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerInvoice.invoiceNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInvoice.invoiceNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInvoice.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-invoice.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInvoice.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-invoice.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="invoiceNo">Invoice no</label>
    <input type="text" id="invoiceNo" name="invoiceNo" value="${fn:escapeXml(brokerInvoice.invoiceNo)}" />
    <span class="hint"><fmt:message key="hint.invoice-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="invoiceNo">Invoice no</label>
    <input type="text" id="invoiceNo" name="invoiceNo" value="${fn:escapeXml(brokerInvoice.invoiceNo)}" />
    <span class="hint"><fmt:message key="hint.invoice-no" /></span>
  </div>
  <c:if test="${brokerInvoice.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-invoice.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerInvoice.grossAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInvoice.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerInvoice.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerInvoice.invoiceNo == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInvoice.invoiceNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(brokerInvoice.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(brokerInvoice.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerInvoice.countryCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInvoice.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="invoiceNo">Invoice no</label>
    <input type="text" id="invoiceNo" name="invoiceNo" value="${fn:escapeXml(brokerInvoice.invoiceNo)}" />
    <span class="hint"><fmt:message key="hint.invoice-no" /></span>
  </div>
  <c:if test="${brokerInvoice.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-invoice.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInvoice.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-invoice.priority.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInvoice.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-invoice.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(brokerInvoice.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerInvoice.effectiveDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInvoice.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="invoiceNo">Invoice no</label>
    <input type="text" id="invoiceNo" name="invoiceNo" value="${fn:escapeXml(brokerInvoice.invoiceNo)}" />
    <span class="hint"><fmt:message key="hint.invoice-no" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerInvoice.updatedTs == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInvoice.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="invoiceNo">Invoice no</label>
    <input type="text" id="invoiceNo" name="invoiceNo" value="${fn:escapeXml(brokerInvoice.invoiceNo)}" />
    <span class="hint"><fmt:message key="hint.invoice-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(brokerInvoice.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerInvoice.countryCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInvoice.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerInvoice.lineCount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInvoice.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInvoice.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-invoice.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInvoice.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-invoice.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInvoice.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-invoice.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(brokerInvoice.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(brokerInvoice.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${brokerInvoice.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-invoice.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInvoice.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-invoice.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerInvoice.currencyCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInvoice.currencyCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
