<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-surveyor-search: fleet surveyor after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Surveyor" />
</jsp:include>
<div class="qnm-page qnm-fleet-surveyor">
  <h1>Fleet Surveyor</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Surveyor no</th>
      <th>Fleet ref</th>
      <th>Sum insured</th>
      <th>Settlement date</th>
      <th>Vessel name</th>
      <th>Priority</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetSurveyorList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.surveyorNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${fleetSurveyor.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-surveyor.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${fleetSurveyor.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-surveyor.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${fleetSurveyor.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-surveyor.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetSurveyor.sumInsured == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetSurveyor.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetSurveyor.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-surveyor.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(fleetSurveyor.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(fleetSurveyor.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
