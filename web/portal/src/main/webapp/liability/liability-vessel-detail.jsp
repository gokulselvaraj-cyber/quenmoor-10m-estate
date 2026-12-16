<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-vessel-detail: liability vessel for the monthly bordereau --%>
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
  <c:choose>
    <c:when test="${liabilityVessel.taxAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityVessel.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(liabilityVessel.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${liabilityVessel.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-vessel.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityVessel.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-vessel.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(liabilityVessel.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${liabilityVessel.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-vessel.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityVessel.portOfDischarge == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityVessel.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
