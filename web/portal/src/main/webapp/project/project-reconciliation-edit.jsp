<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-reconciliation-edit: project reconciliation for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Reconciliation" />
</jsp:include>
<div class="qnm-page qnm-project-reconciliation">
  <h1>Project Reconciliation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reconciliation no</th>
      <th>Project ref</th>
      <th>Status code</th>
      <th>Container count</th>
      <th>Deductible amount</th>
      <th>Voyage ref</th>
      <th>Remarks</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectReconciliationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reconciliationNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(projectReconciliation.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${projectReconciliation.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-reconciliation.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectReconciliation.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-reconciliation.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${projectReconciliation.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-reconciliation.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectReconciliation.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-reconciliation.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectReconciliation.deductibleAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReconciliation.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectReconciliation.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-reconciliation.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${projectReconciliation.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-reconciliation.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${projectReconciliation.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-reconciliation.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(projectReconciliation.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${projectReconciliation.voyageRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReconciliation.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectReconciliation.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-reconciliation.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectReconciliation.grossAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReconciliation.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectReconciliation.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-reconciliation.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${projectReconciliation.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-reconciliation.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(projectReconciliation.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(projectReconciliation.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${projectReconciliation.projectRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReconciliation.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectReconciliation.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-reconciliation.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${projectReconciliation.reconciliationNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-reconciliation.reconciliation-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(projectReconciliation.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${projectReconciliation.remarks == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReconciliation.remarks}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(projectReconciliation.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${projectReconciliation.voyageRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReconciliation.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectReconciliation.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-reconciliation.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(projectReconciliation.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(projectReconciliation.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(projectReconciliation.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${projectReconciliation.treatyRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReconciliation.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectReconciliation.remarks == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReconciliation.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectReconciliation.containerCount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReconciliation.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectReconciliation.remarks == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReconciliation.remarks}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
