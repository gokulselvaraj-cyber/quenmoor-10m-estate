<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-inland-incident-list: emea inland incident after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Inland Incident" />
</jsp:include>
<div class="qnm-page qnm-emea-inland-incident">
  <h1>Emea Inland Incident</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Incident no</th>
      <th>Inland ref</th>
      <th>Rate pct</th>
      <th>Container count</th>
      <th>Status code</th>
      <th>Created ts</th>
      <th>Voyage ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaInlandIncidentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.incidentNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaInlandIncident.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-incident.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandIncident.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-incident.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(emeaInlandIncident.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaInlandIncident.currencyCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandIncident.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandIncident.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-incident.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandIncident.inlandRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-incident.inland-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(emeaInlandIncident.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="incidentNo">Incident no</label>
    <input type="text" id="incidentNo" name="incidentNo" value="${fn:escapeXml(emeaInlandIncident.incidentNo)}" />
    <span class="hint"><fmt:message key="hint.incident-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaInlandIncident.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(emeaInlandIncident.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${emeaInlandIncident.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-incident.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandIncident.currencyCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandIncident.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaInlandIncident.currencyCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandIncident.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaInlandIncident.incidentNo == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandIncident.incidentNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandIncident.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-incident.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(emeaInlandIncident.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${emeaInlandIncident.incidentNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-incident.incident-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandIncident.inlandRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-incident.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandIncident.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-incident.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandIncident.contactEmail == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandIncident.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandIncident.incidentNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-incident.incident-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandIncident.voyageRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandIncident.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaInlandIncident.portOfDischarge == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandIncident.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandIncident.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-incident.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandIncident.statusCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandIncident.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandIncident.inlandRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-incident.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandIncident.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-incident.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandIncident.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-incident.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandIncident.currencyCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandIncident.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(emeaInlandIncident.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${emeaInlandIncident.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-incident.vessel-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
