<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-route-summary: transit route when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Route" />
</jsp:include>
<div class="qnm-page qnm-transit-route">
  <h1>Transit Route</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Route no</th>
      <th>Transit ref</th>
      <th>Rate pct</th>
      <th>Broker ref</th>
      <th>Priority</th>
      <th>Line count</th>
      <th>Port of discharge</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitRouteList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.routeNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${transitRoute.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-route.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitRoute.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-route.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitRoute.lineCount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRoute.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitRoute.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${transitRoute.portOfDischarge == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRoute.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitRoute.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-route.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitRoute.taxAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRoute.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitRoute.routeNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-route.route-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitRoute.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-route.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitRoute.lineCount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRoute.lineCount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
