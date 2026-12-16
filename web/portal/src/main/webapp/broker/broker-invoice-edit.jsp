<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-invoice-edit: broker invoice for the claims handler queue --%>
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
    <c:when test="${brokerInvoice.lineCount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInvoice.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerInvoice.effectiveDate == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInvoice.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(brokerInvoice.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${brokerInvoice.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-invoice.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInvoice.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-invoice.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(brokerInvoice.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerInvoice.updatedTs == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInvoice.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInvoice.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-invoice.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInvoice.invoiceNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-invoice.invoice-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInvoice.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-invoice.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInvoice.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-invoice.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(brokerInvoice.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerInvoice.invoiceNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInvoice.invoiceNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(brokerInvoice.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerInvoice.approvedFlag == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInvoice.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInvoice.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-invoice.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerInvoice.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerInvoice.currencyCode == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInvoice.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(brokerInvoice.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${brokerInvoice.invoiceNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-invoice.invoice-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(brokerInvoice.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${brokerInvoice.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-invoice.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(brokerInvoice.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerInvoice.lienFlag == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInvoice.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInvoice.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-invoice.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInvoice.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-invoice.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerInvoice.effectiveDate == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInvoice.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInvoice.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-invoice.line-count.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
