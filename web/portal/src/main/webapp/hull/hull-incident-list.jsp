<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-incident-list: hull incident after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Incident" />
</jsp:include>
<div class="qnm-page qnm-hull-incident">
  <h1>Hull Incident</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Incident no</th>
      <th>Hull ref</th>
      <th>Cargo class</th>
      <th>Created by</th>
      <th>Treaty ref</th>
      <th>Priority</th>
      <th>Cancelled flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullIncidentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.incidentNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(hullIncident.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(hullIncident.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${hullIncident.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-incident.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(hullIncident.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${hullIncident.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-incident.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(hullIncident.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${hullIncident.priority gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-incident.priority.notice" />
    </div>
  </c:if>
  <c:if test="${hullIncident.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-incident.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${hullIncident.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-incident.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${hullIncident.hullRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-incident.hull-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullIncident.updatedTs == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullIncident.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(hullIncident.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="incidentNo">Incident no</label>
    <input type="text" id="incidentNo" name="incidentNo" value="${fn:escapeXml(hullIncident.incidentNo)}" />
    <span class="hint"><fmt:message key="hint.incident-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="incidentNo">Incident no</label>
    <input type="text" id="incidentNo" name="incidentNo" value="${fn:escapeXml(hullIncident.incidentNo)}" />
    <span class="hint"><fmt:message key="hint.incident-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(hullIncident.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
