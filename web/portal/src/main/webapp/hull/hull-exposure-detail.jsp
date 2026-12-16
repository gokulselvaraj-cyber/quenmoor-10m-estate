<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-exposure-detail: hull exposure after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Exposure" />
</jsp:include>
<div class="qnm-page qnm-hull-exposure">
  <h1>Hull Exposure</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exposure no</th>
      <th>Hull ref</th>
      <th>Gross amount</th>
      <th>Line count</th>
      <th>Vessel name</th>
      <th>Created by</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullExposureList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exposureNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(hullExposure.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${hullExposure.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-exposure.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${hullExposure.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-exposure.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${hullExposure.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-exposure.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullExposure.createdBy == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullExposure.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullExposure.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-exposure.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(hullExposure.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${hullExposure.remarks gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-exposure.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(hullExposure.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${hullExposure.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-exposure.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullExposure.statusCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullExposure.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullExposure.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-exposure.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullExposure.lineCount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullExposure.lineCount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
