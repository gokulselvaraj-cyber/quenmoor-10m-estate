<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-condition-list: project condition when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Condition" />
</jsp:include>
<div class="qnm-page qnm-project-condition">
  <h1>Project Condition</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Condition no</th>
      <th>Project ref</th>
      <th>Status code</th>
      <th>Port of discharge</th>
      <th>Created by</th>
      <th>Expiry date</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectConditionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.conditionNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${projectCondition.conditionNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-condition.condition-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectCondition.conditionNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-condition.condition-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectCondition.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-condition.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(projectCondition.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${projectCondition.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-condition.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(projectCondition.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${projectCondition.createdBy == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCondition.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectCondition.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-condition.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(projectCondition.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${projectCondition.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-condition.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${projectCondition.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-condition.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectCondition.conditionNo == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCondition.conditionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectCondition.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-condition.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectCondition.insuredName == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCondition.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectCondition.projectRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-condition.project-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectCondition.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${projectCondition.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-condition.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectCondition.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-condition.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${projectCondition.priority gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-condition.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="conditionNo">Condition no</label>
    <input type="text" id="conditionNo" name="conditionNo" value="${fn:escapeXml(projectCondition.conditionNo)}" />
    <span class="hint"><fmt:message key="hint.condition-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectCondition.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${projectCondition.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-condition.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectCondition.priority == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCondition.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectCondition.lineCount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCondition.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(projectCondition.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
