<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-incident-summary: reinsurance incident for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Incident" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-incident">
  <h1>Reinsurance Incident</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Incident no</th>
      <th>Reinsurance ref</th>
      <th>Created ts</th>
      <th>Lien flag</th>
      <th>Status code</th>
      <th>Vessel name</th>
      <th>Voyage ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceIncidentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.incidentNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${reinsuranceIncident.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-incident.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceIncident.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-incident.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceIncident.reinsuranceRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceIncident.reinsuranceRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(reinsuranceIncident.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(reinsuranceIncident.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceIncident.sumInsured == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceIncident.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceIncident.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-incident.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceIncident.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-incident.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceIncident.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-incident.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceIncident.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-incident.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceIncident.incidentNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceIncident.incidentNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceIncident.reinsuranceRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-incident.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceIncident.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-incident.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceIncident.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-incident.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(reinsuranceIncident.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${reinsuranceIncident.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-incident.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceIncident.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-incident.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceIncident.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-incident.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceIncident.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-incident.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(reinsuranceIncident.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceIncident.lienFlag == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceIncident.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(reinsuranceIncident.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceIncident.reinsuranceRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceIncident.reinsuranceRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceIncident.currencyCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceIncident.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(reinsuranceIncident.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${reinsuranceIncident.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-incident.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceIncident.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-incident.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="incidentNo">Incident no</label>
    <input type="text" id="incidentNo" name="incidentNo" value="${fn:escapeXml(reinsuranceIncident.incidentNo)}" />
    <span class="hint"><fmt:message key="hint.incident-no" /></span>
  </div>
  <c:if test="${reinsuranceIncident.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-incident.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceIncident.reinsuranceRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-incident.reinsurance-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
