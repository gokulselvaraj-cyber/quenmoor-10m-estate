<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-incident-detail: transit incident for the quarter-end accrual --%>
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
    <label for="incidentNo">Incident no</label>
    <input type="text" id="incidentNo" name="incidentNo" value="${fn:escapeXml(transitIncident.incidentNo)}" />
    <span class="hint"><fmt:message key="hint.incident-no" /></span>
  </div>
  <c:choose>
    <c:when test="${transitIncident.brokerRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(transitIncident.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(transitIncident.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${transitIncident.incidentNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.incidentNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitIncident.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${transitIncident.portOfLoading == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(transitIncident.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${transitIncident.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-incident.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${transitIncident.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-incident.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitIncident.lienFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(transitIncident.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${transitIncident.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-incident.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitIncident.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-incident.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${transitIncident.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-incident.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="incidentNo">Incident no</label>
    <input type="text" id="incidentNo" name="incidentNo" value="${fn:escapeXml(transitIncident.incidentNo)}" />
    <span class="hint"><fmt:message key="hint.incident-no" /></span>
  </div>
  <c:choose>
    <c:when test="${transitIncident.incidentNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.incidentNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitIncident.transitRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-incident.transit-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitIncident.sumInsured == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitIncident.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-incident.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(transitIncident.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${transitIncident.priority gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-incident.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitIncident.brokerRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitIncident.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-incident.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitIncident.effectiveDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitIncident.vesselName == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.vesselName}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
