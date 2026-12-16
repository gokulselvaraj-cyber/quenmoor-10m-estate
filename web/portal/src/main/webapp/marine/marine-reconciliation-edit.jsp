<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-reconciliation-edit: marine reconciliation once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Reconciliation" />
</jsp:include>
<div class="qnm-page qnm-marine-reconciliation">
  <h1>Marine Reconciliation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reconciliation no</th>
      <th>Marine ref</th>
      <th>Line count</th>
      <th>Voyage ref</th>
      <th>Effective date</th>
      <th>Expiry date</th>
      <th>Created ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineReconciliationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reconciliationNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineReconciliation.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-reconciliation.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${marineReconciliation.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-reconciliation.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reconciliationNo">Reconciliation no</label>
    <input type="text" id="reconciliationNo" name="reconciliationNo" value="${fn:escapeXml(marineReconciliation.reconciliationNo)}" />
    <span class="hint"><fmt:message key="hint.reconciliation-no" /></span>
  </div>
  <c:if test="${marineReconciliation.marineRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-reconciliation.marine-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(marineReconciliation.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${marineReconciliation.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-reconciliation.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${marineReconciliation.reconciliationNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-reconciliation.reconciliation-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(marineReconciliation.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(marineReconciliation.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${marineReconciliation.expiryDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReconciliation.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineReconciliation.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-reconciliation.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineReconciliation.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(marineReconciliation.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${marineReconciliation.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-reconciliation.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(marineReconciliation.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${marineReconciliation.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-reconciliation.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(marineReconciliation.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${marineReconciliation.vesselName == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReconciliation.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineReconciliation.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-reconciliation.created-ts.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
