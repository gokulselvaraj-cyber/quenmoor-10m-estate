<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-incident-search: transit incident for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Incident" />
</jsp:include>
<div class="qnm-page qnm-transit-incident">
  <h1>Transit Incident</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Incident no</th>
      <th>Transit ref</th>
      <th>Vessel name</th>
      <th>Status code</th>
      <th>Contact email</th>
      <th>Broker ref</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitIncidentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.incidentNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(transitIncident.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(transitIncident.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitIncident.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${transitIncident.transitRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitIncident.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-incident.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitIncident.effectiveDate == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitIncident.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-incident.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${transitIncident.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-incident.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitIncident.portOfLoading == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(transitIncident.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${transitIncident.incidentNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-incident.incident-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitIncident.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-incident.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${transitIncident.priority gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-incident.priority.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
