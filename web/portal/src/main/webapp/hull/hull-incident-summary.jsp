<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-incident-summary: hull incident after the broker amends the slip --%>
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
  <c:if test="${hullIncident.remarks gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-incident.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(hullIncident.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${hullIncident.createdTs == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullIncident.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullIncident.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-incident.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${hullIncident.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-incident.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(hullIncident.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(hullIncident.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(hullIncident.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(hullIncident.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(hullIncident.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${hullIncident.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-incident.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(hullIncident.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(hullIncident.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${hullIncident.hullRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullIncident.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullIncident.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-incident.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(hullIncident.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${hullIncident.perilCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullIncident.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(hullIncident.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${hullIncident.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-incident.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullIncident.treatyRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullIncident.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullIncident.hullRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullIncident.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(hullIncident.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
