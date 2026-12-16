<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-liability-ledger-list: emea liability ledger so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Liability Ledger" />
</jsp:include>
<div class="qnm-page qnm-emea-liability-ledger">
  <h1>Emea Liability Ledger</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Ledger no</th>
      <th>Liability ref</th>
      <th>Cancelled flag</th>
      <th>Updated ts</th>
      <th>Effective date</th>
      <th>Tax amount</th>
      <th>Settlement date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaLiabilityLedgerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.ledgerNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(emeaLiabilityLedger.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(emeaLiabilityLedger.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${emeaLiabilityLedger.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-ledger.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilityLedger.currencyCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityLedger.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaLiabilityLedger.ledgerNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-ledger.ledger-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilityLedger.createdBy == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityLedger.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaLiabilityLedger.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-ledger.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(emeaLiabilityLedger.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${emeaLiabilityLedger.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-ledger.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityLedger.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-ledger.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilityLedger.approvedFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityLedger.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaLiabilityLedger.countryCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityLedger.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaLiabilityLedger.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-ledger.currency-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
