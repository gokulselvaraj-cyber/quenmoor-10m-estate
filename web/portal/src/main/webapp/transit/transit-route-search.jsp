<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-route-search: transit route once the treaty year rolls over --%>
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
  <c:choose>
    <c:when test="${transitRoute.ratePct == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRoute.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitRoute.taxAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRoute.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitRoute.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${transitRoute.routeNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-route.route-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitRoute.portOfDischarge == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRoute.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitRoute.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-route.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitRoute.transitRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRoute.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitRoute.routeNo == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRoute.routeNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitRoute.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-route.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${transitRoute.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-route.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(transitRoute.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${transitRoute.brokerRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRoute.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(transitRoute.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${transitRoute.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-route.line-count.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
