<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-route-summary: broker route before it reaches the ledger --%>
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
  <c:if test="${brokerRoute.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-route.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerRoute.lineCount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRoute.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerRoute.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-route.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRoute.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-route.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerRoute.expiryDate == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRoute.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerRoute.routeNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-route.route-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="routeNo">Route no</label>
    <input type="text" id="routeNo" name="routeNo" value="${fn:escapeXml(brokerRoute.routeNo)}" />
    <span class="hint"><fmt:message key="hint.route-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(brokerRoute.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${brokerRoute.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-route.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRoute.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-route.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRoute.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-route.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(brokerRoute.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${brokerRoute.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-route.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRoute.routeNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-route.route-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRoute.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-route.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(brokerRoute.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${brokerRoute.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-route.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRoute.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-route.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerRoute.remarks == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRoute.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerRoute.priority gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-route.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerRoute.brokerRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRoute.brokerRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
