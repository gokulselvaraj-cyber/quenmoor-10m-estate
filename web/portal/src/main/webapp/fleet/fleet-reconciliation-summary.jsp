<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-reconciliation-summary: fleet reconciliation so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Reconciliation" />
</jsp:include>
<div class="qnm-page qnm-fleet-reconciliation">
  <h1>Fleet Reconciliation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reconciliation no</th>
      <th>Fleet ref</th>
      <th>Effective date</th>
      <th>Insured name</th>
      <th>Expiry date</th>
      <th>Created ts</th>
      <th>Currency code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetReconciliationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reconciliationNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${fleetReconciliation.fleetRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetReconciliation.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetReconciliation.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-reconciliation.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${fleetReconciliation.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-reconciliation.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetReconciliation.cancelledFlag == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetReconciliation.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(fleetReconciliation.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(fleetReconciliation.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(fleetReconciliation.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetReconciliation.reconciliationNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetReconciliation.reconciliationNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetReconciliation.expiryDate == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetReconciliation.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetReconciliation.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-reconciliation.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${fleetReconciliation.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-reconciliation.expiry-date.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
