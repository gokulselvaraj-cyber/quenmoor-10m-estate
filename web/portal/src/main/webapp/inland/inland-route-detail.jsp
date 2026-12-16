<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-route-detail: inland route for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Route" />
</jsp:include>
<div class="qnm-page qnm-inland-route">
  <h1>Inland Route</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Route no</th>
      <th>Inland ref</th>
      <th>Insured name</th>
      <th>Gross amount</th>
      <th>Remarks</th>
      <th>Settlement date</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandRouteList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.routeNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandRoute.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-route.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${inlandRoute.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-route.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandRoute.routeNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRoute.routeNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandRoute.remarks == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRoute.remarks}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandRoute.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandRoute.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="routeNo">Route no</label>
    <input type="text" id="routeNo" name="routeNo" value="${fn:escapeXml(inlandRoute.routeNo)}" />
    <span class="hint"><fmt:message key="hint.route-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(inlandRoute.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(inlandRoute.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandRoute.cargoClass == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRoute.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandRoute.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-route.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(inlandRoute.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(inlandRoute.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${inlandRoute.routeNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-route.route-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="routeNo">Route no</label>
    <input type="text" id="routeNo" name="routeNo" value="${fn:escapeXml(inlandRoute.routeNo)}" />
    <span class="hint"><fmt:message key="hint.route-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(inlandRoute.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${inlandRoute.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-route.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandRoute.grossAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRoute.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandRoute.inlandRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-route.inland-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandRoute.quantity == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRoute.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandRoute.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-route.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandRoute.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-route.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandRoute.effectiveDate == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRoute.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandRoute.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-route.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandRoute.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-route.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${inlandRoute.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-route.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandRoute.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-route.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${inlandRoute.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-route.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(inlandRoute.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(inlandRoute.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${inlandRoute.routeNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-route.route-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandRoute.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-route.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandRoute.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(inlandRoute.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${inlandRoute.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-route.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandRoute.settlementDate == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRoute.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandRoute.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-route.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandRoute.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-route.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="routeNo">Route no</label>
    <input type="text" id="routeNo" name="routeNo" value="${fn:escapeXml(inlandRoute.routeNo)}" />
    <span class="hint"><fmt:message key="hint.route-no" /></span>
  </div>
  <c:if test="${inlandRoute.inlandRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-route.inland-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
