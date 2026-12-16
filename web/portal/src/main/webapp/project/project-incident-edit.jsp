<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-incident-edit: project incident once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Incident" />
</jsp:include>
<div class="qnm-page qnm-project-incident">
  <h1>Project Incident</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Incident no</th>
      <th>Project ref</th>
      <th>Rate pct</th>
      <th>Broker ref</th>
      <th>Line count</th>
      <th>Lien flag</th>
      <th>Priority</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectIncidentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.incidentNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.priority}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectIncident.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${projectIncident.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-incident.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectIncident.projectRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectIncident.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(projectIncident.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${projectIncident.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-incident.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(projectIncident.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${projectIncident.voyageRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectIncident.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectIncident.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${projectIncident.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-incident.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${projectIncident.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-incident.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${projectIncident.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-incident.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectIncident.incidentNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectIncident.incidentNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectIncident.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-incident.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${projectIncident.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-incident.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectIncident.incidentNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectIncident.incidentNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectIncident.incidentNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectIncident.incidentNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectIncident.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(projectIncident.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${projectIncident.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-incident.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(projectIncident.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${projectIncident.incidentNo == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectIncident.incidentNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectIncident.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-incident.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${projectIncident.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-incident.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(projectIncident.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(projectIncident.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(projectIncident.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${projectIncident.voyageRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectIncident.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectIncident.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-incident.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectIncident.priority gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-incident.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectIncident.brokerRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectIncident.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectIncident.perilCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectIncident.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectIncident.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-incident.created-ts.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
