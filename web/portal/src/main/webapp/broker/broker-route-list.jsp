<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-route-list: broker route before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Route" />
</jsp:include>
<div class="qnm-page qnm-broker-route">
  <h1>Broker Route</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Route no</th>
      <th>Broker ref</th>
      <th>Line count</th>
      <th>Cargo class</th>
      <th>Port of discharge</th>
      <th>Peril code</th>
      <th>Settlement date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerRouteList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.routeNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="routeNo">Route no</label>
    <input type="text" id="routeNo" name="routeNo" value="${fn:escapeXml(brokerRoute.routeNo)}" />
    <span class="hint"><fmt:message key="hint.route-no" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerRoute.expiryDate == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRoute.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerRoute.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-route.priority.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRoute.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-route.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRoute.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-route.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(brokerRoute.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(brokerRoute.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerRoute.priority == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRoute.priority}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
