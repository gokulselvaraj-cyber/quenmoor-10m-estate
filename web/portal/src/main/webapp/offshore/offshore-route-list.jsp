<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-route-list: offshore route ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Route" />
</jsp:include>
<div class="qnm-page qnm-offshore-route">
  <h1>Offshore Route</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Route no</th>
      <th>Offshore ref</th>
      <th>Deductible amount</th>
      <th>Lien flag</th>
      <th>Net amount</th>
      <th>Gross weight kg</th>
      <th>Currency code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreRouteList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.routeNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${offshoreRoute.routeNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreRoute.routeNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreRoute.routeNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-route.route-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreRoute.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-route.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreRoute.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-route.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreRoute.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-route.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreRoute.routeNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreRoute.routeNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreRoute.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-route.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(offshoreRoute.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(offshoreRoute.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreRoute.netAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreRoute.netAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
