<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-incident-summary: transit incident when the surveyor report arrives --%>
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
  <c:choose>
    <c:when test="${transitIncident.containerCount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitIncident.grossWeightKg == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitIncident.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-incident.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${transitIncident.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-incident.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitIncident.ratePct == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitIncident.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-incident.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitIncident.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-incident.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${transitIncident.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-incident.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitIncident.ratePct == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitIncident.portOfLoading == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitIncident.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-incident.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${transitIncident.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-incident.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${transitIncident.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-incident.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitIncident.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-incident.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(transitIncident.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${transitIncident.ratePct == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(transitIncident.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${transitIncident.incidentNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-incident.incident-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitIncident.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-incident.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${transitIncident.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-incident.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${transitIncident.priority gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-incident.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitIncident.statusCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitIncident.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-incident.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${transitIncident.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-incident.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitIncident.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-incident.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${transitIncident.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-incident.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(transitIncident.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${transitIncident.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-incident.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(transitIncident.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${transitIncident.portOfLoading == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitIncident.effectiveDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(transitIncident.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(transitIncident.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(transitIncident.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${transitIncident.effectiveDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitIncident.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-incident.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="incidentNo">Incident no</label>
    <input type="text" id="incidentNo" name="incidentNo" value="${fn:escapeXml(transitIncident.incidentNo)}" />
    <span class="hint"><fmt:message key="hint.incident-no" /></span>
  </div>
  <c:if test="${transitIncident.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-incident.effective-date.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
