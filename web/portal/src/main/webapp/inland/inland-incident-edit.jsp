<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-incident-edit: inland incident for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Incident" />
</jsp:include>
<div class="qnm-page qnm-inland-incident">
  <h1>Inland Incident</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Incident no</th>
      <th>Inland ref</th>
      <th>Updated ts</th>
      <th>Country code</th>
      <th>Port of loading</th>
      <th>Status code</th>
      <th>Expiry date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandIncidentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.incidentNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandIncident.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-incident.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandIncident.expiryDate == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandIncident.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(inlandIncident.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandIncident.portOfLoading == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandIncident.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandIncident.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-incident.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(inlandIncident.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${inlandIncident.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-incident.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandIncident.lienFlag == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandIncident.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandIncident.incidentNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-incident.incident-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(inlandIncident.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(inlandIncident.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(inlandIncident.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(inlandIncident.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(inlandIncident.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${inlandIncident.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-incident.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandIncident.incidentNo == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandIncident.incidentNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(inlandIncident.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
