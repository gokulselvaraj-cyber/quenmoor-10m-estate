<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-incident-summary: inland incident ahead of the audit cut-off --%>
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
  <c:choose>
    <c:when test="${inlandIncident.settlementDate == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandIncident.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(inlandIncident.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(inlandIncident.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(inlandIncident.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${inlandIncident.inlandRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-incident.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandIncident.incidentNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-incident.incident-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(inlandIncident.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandIncident.incidentNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandIncident.incidentNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandIncident.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-incident.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandIncident.incidentNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-incident.incident-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandIncident.inlandRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandIncident.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandIncident.inlandRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandIncident.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(inlandIncident.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandIncident.perilCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandIncident.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandIncident.lineCount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandIncident.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandIncident.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-incident.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandIncident.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:if test="${inlandIncident.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-incident.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandIncident.perilCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandIncident.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandIncident.statusCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandIncident.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(inlandIncident.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${inlandIncident.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-incident.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${inlandIncident.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-incident.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandIncident.perilCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandIncident.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(inlandIncident.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandIncident.incidentNo == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandIncident.incidentNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandIncident.incidentNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandIncident.incidentNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(inlandIncident.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandIncident.incidentNo == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandIncident.incidentNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandIncident.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-incident.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandIncident.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-incident.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandIncident.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-incident.peril-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
