<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-vessel-list: liability vessel when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Vessel" />
</jsp:include>
<div class="qnm-page qnm-liability-vessel">
  <h1>Liability Vessel</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Vessel no</th>
      <th>Liability ref</th>
      <th>Vessel name</th>
      <th>Status code</th>
      <th>Created by</th>
      <th>Port of discharge</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityVesselList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.vesselNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${liabilityVessel.liabilityRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-vessel.liability-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityVessel.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-vessel.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityVessel.liabilityRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityVessel.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityVessel.liabilityRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityVessel.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityVessel.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-vessel.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityVessel.vesselNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityVessel.vesselNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityVessel.vesselNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityVessel.vesselNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityVessel.portOfDischarge == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityVessel.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityVessel.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-vessel.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityVessel.statusCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityVessel.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(liabilityVessel.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(liabilityVessel.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${liabilityVessel.vesselNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-vessel.vessel-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityVessel.liabilityRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-vessel.liability-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityVessel.ratePct == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityVessel.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityVessel.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-vessel.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(liabilityVessel.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${liabilityVessel.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-vessel.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(liabilityVessel.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${liabilityVessel.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-vessel.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityVessel.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-vessel.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityVessel.vesselName == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityVessel.vesselName}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
