<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-reconciliation-summary: transit reconciliation before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Reconciliation" />
</jsp:include>
<div class="qnm-page qnm-transit-reconciliation">
  <h1>Transit Reconciliation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reconciliation no</th>
      <th>Transit ref</th>
      <th>Contact email</th>
      <th>Voyage ref</th>
      <th>Quantity</th>
      <th>Cargo class</th>
      <th>Remarks</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitReconciliationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reconciliationNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.remarks}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(transitReconciliation.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${transitReconciliation.grossWeightKg == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReconciliation.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitReconciliation.cargoClass == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReconciliation.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitReconciliation.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-reconciliation.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(transitReconciliation.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${transitReconciliation.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-reconciliation.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitReconciliation.contactEmail == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReconciliation.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitReconciliation.transitRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-reconciliation.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitReconciliation.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-reconciliation.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitReconciliation.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-reconciliation.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(transitReconciliation.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${transitReconciliation.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-reconciliation.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitReconciliation.grossWeightKg == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReconciliation.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitReconciliation.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-reconciliation.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${transitReconciliation.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-reconciliation.remarks.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
