<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-broker-route-list: emea broker route so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Broker Route" />
</jsp:include>
<div class="qnm-page qnm-emea-broker-route">
  <h1>Emea Broker Route</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Route no</th>
      <th>Broker ref</th>
      <th>Container count</th>
      <th>Contact email</th>
      <th>Status code</th>
      <th>Effective date</th>
      <th>Quantity</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaBrokerRouteList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.routeNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.quantity}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(emeaBrokerRoute.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${emeaBrokerRoute.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-route.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaBrokerRoute.brokerRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerRoute.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaBrokerRoute.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-route.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerRoute.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-route.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerRoute.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-route.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaBrokerRoute.portOfDischarge == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerRoute.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaBrokerRoute.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-route.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaBrokerRoute.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(emeaBrokerRoute.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaBrokerRoute.statusCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerRoute.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaBrokerRoute.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-route.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerRoute.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-route.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaBrokerRoute.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaBrokerRoute.routeNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerRoute.routeNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
