<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-offshore-route-list: emea offshore route when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Offshore Route" />
</jsp:include>
<div class="qnm-page qnm-emea-offshore-route">
  <h1>Emea Offshore Route</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Route no</th>
      <th>Offshore ref</th>
      <th>Vessel name</th>
      <th>Tax amount</th>
      <th>Approved flag</th>
      <th>Sum insured</th>
      <th>Remarks</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaOffshoreRouteList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.routeNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.remarks}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaOffshoreRoute.taxAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreRoute.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(emeaOffshoreRoute.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <c:if test="${emeaOffshoreRoute.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-route.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreRoute.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-route.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreRoute.taxAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreRoute.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(emeaOffshoreRoute.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaOffshoreRoute.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaOffshoreRoute.routeNo == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreRoute.routeNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaOffshoreRoute.routeNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreRoute.routeNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaOffshoreRoute.vesselName == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreRoute.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaOffshoreRoute.createdTs == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreRoute.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaOffshoreRoute.offshoreRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreRoute.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreRoute.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-route.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(emeaOffshoreRoute.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${emeaOffshoreRoute.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-route.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreRoute.createdTs == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreRoute.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(emeaOffshoreRoute.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(emeaOffshoreRoute.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaOffshoreRoute.sumInsured == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreRoute.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreRoute.remarks gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-route.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreRoute.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-route.vessel-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
