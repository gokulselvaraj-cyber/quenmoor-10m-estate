<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-reconciliation-edit: liability reconciliation for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Reconciliation" />
</jsp:include>
<div class="qnm-page qnm-liability-reconciliation">
  <h1>Liability Reconciliation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reconciliation no</th>
      <th>Liability ref</th>
      <th>Voyage ref</th>
      <th>Deductible amount</th>
      <th>Cancelled flag</th>
      <th>Settlement date</th>
      <th>Priority</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityReconciliationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reconciliationNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.priority}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${liabilityReconciliation.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-reconciliation.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(liabilityReconciliation.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(liabilityReconciliation.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${liabilityReconciliation.reconciliationNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-reconciliation.reconciliation-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityReconciliation.priority gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-reconciliation.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityReconciliation.reconciliationNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityReconciliation.reconciliationNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityReconciliation.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(liabilityReconciliation.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${liabilityReconciliation.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-reconciliation.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reconciliationNo">Reconciliation no</label>
    <input type="text" id="reconciliationNo" name="reconciliationNo" value="${fn:escapeXml(liabilityReconciliation.reconciliationNo)}" />
    <span class="hint"><fmt:message key="hint.reconciliation-no" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityReconciliation.priority == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityReconciliation.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityReconciliation.deductibleAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityReconciliation.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityReconciliation.liabilityRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityReconciliation.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityReconciliation.priority == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityReconciliation.priority}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(liabilityReconciliation.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${liabilityReconciliation.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-reconciliation.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityReconciliation.liabilityRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-reconciliation.liability-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityReconciliation.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:if test="${liabilityReconciliation.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-reconciliation.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityReconciliation.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(liabilityReconciliation.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${liabilityReconciliation.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-reconciliation.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityReconciliation.priority == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityReconciliation.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityReconciliation.priority gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-reconciliation.priority.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityReconciliation.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-reconciliation.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(liabilityReconciliation.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityReconciliation.settlementDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityReconciliation.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityReconciliation.cancelledFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityReconciliation.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityReconciliation.reconciliationNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityReconciliation.reconciliationNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityReconciliation.reconciliationNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityReconciliation.reconciliationNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityReconciliation.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-reconciliation.deductible-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
