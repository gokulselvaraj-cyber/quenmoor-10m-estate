<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-incident-list: transit incident once the treaty year rolls over --%>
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
    <c:when test="${transitIncident.portOfLoading == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitIncident.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-incident.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(transitIncident.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${transitIncident.transitRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-incident.transit-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitIncident.contactEmail == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitIncident.effectiveDate == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitIncident.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-incident.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${transitIncident.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-incident.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitIncident.sumInsured == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitIncident.priority gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-incident.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitIncident.sumInsured == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitIncident.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-incident.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitIncident.brokerRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitIncident.incidentNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.incidentNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(transitIncident.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${transitIncident.grossWeightKg == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitIncident.lienFlag == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="incidentNo">Incident no</label>
    <input type="text" id="incidentNo" name="incidentNo" value="${fn:escapeXml(transitIncident.incidentNo)}" />
    <span class="hint"><fmt:message key="hint.incident-no" /></span>
  </div>
  <c:if test="${transitIncident.incidentNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-incident.incident-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitIncident.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-incident.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitIncident.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-incident.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${transitIncident.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-incident.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitIncident.transitRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(transitIncident.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${transitIncident.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-incident.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(transitIncident.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${transitIncident.incidentNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-incident.incident-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(transitIncident.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(transitIncident.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(transitIncident.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${transitIncident.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-incident.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitIncident.transitRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitIncident.transitRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
