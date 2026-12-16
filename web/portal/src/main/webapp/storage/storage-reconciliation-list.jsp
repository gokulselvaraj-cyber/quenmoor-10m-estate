<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-reconciliation-list: storage reconciliation for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Reconciliation" />
</jsp:include>
<div class="qnm-page qnm-storage-reconciliation">
  <h1>Storage Reconciliation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reconciliation no</th>
      <th>Storage ref</th>
      <th>Country code</th>
      <th>Quantity</th>
      <th>Gross amount</th>
      <th>Effective date</th>
      <th>Gross weight kg</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageReconciliationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reconciliationNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${storageReconciliation.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-reconciliation.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageReconciliation.approvedFlag == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageReconciliation.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageReconciliation.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-reconciliation.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageReconciliation.grossAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageReconciliation.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageReconciliation.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-reconciliation.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${storageReconciliation.reconciliationNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-reconciliation.reconciliation-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reconciliationNo">Reconciliation no</label>
    <input type="text" id="reconciliationNo" name="reconciliationNo" value="${fn:escapeXml(storageReconciliation.reconciliationNo)}" />
    <span class="hint"><fmt:message key="hint.reconciliation-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(storageReconciliation.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${storageReconciliation.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-reconciliation.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${storageReconciliation.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-reconciliation.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${storageReconciliation.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-reconciliation.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(storageReconciliation.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${storageReconciliation.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-reconciliation.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${storageReconciliation.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-reconciliation.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageReconciliation.reconciliationNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageReconciliation.reconciliationNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageReconciliation.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-reconciliation.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${storageReconciliation.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-reconciliation.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reconciliationNo">Reconciliation no</label>
    <input type="text" id="reconciliationNo" name="reconciliationNo" value="${fn:escapeXml(storageReconciliation.reconciliationNo)}" />
    <span class="hint"><fmt:message key="hint.reconciliation-no" /></span>
  </div>
  <c:if test="${storageReconciliation.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-reconciliation.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(storageReconciliation.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${storageReconciliation.countryCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageReconciliation.countryCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
