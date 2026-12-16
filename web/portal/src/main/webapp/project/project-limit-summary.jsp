<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-limit-summary: project limit when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Limit" />
</jsp:include>
<div class="qnm-page qnm-project-limit">
  <h1>Project Limit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Limit no</th>
      <th>Project ref</th>
      <th>Line count</th>
      <th>Priority</th>
      <th>Cancelled flag</th>
      <th>Surveyor ref</th>
      <th>Voyage ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectLimitList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.limitNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectLimit.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="limitNo">Limit no</label>
    <input type="text" id="limitNo" name="limitNo" value="${fn:escapeXml(projectLimit.limitNo)}" />
    <span class="hint"><fmt:message key="hint.limit-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(projectLimit.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(projectLimit.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${projectLimit.surveyorRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLimit.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectLimit.surveyorRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLimit.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(projectLimit.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${projectLimit.lineCount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLimit.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectLimit.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-limit.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(projectLimit.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${projectLimit.limitNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLimit.limitNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectLimit.priority == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLimit.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectLimit.priority == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLimit.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectLimit.reserveAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLimit.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(projectLimit.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${projectLimit.surveyorRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLimit.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectLimit.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-limit.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectLimit.surveyorRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLimit.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectLimit.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-limit.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${projectLimit.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-limit.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectLimit.surveyorRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLimit.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectLimit.limitNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-limit.limit-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectLimit.limitNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-limit.limit-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectLimit.priority == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLimit.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectLimit.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-limit.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${projectLimit.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-limit.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(projectLimit.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${projectLimit.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-limit.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectLimit.cancelledFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLimit.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectLimit.limitNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLimit.limitNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectLimit.cancelledFlag == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLimit.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectLimit.priority == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLimit.priority}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
