<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-limit-detail: broker limit for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Limit" />
</jsp:include>
<div class="qnm-page qnm-broker-limit">
  <h1>Broker Limit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Limit no</th>
      <th>Broker ref</th>
      <th>Reserve amount</th>
      <th>Rate pct</th>
      <th>Tax amount</th>
      <th>Quantity</th>
      <th>Cargo class</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerLimitList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.limitNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerLimit.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-limit.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerLimit.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-limit.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerLimit.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-limit.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerLimit.statusCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLimit.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerLimit.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-limit.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerLimit.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-limit.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerLimit.cargoClass == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLimit.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerLimit.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-limit.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(brokerLimit.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerLimit.vesselName == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLimit.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerLimit.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-limit.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(brokerLimit.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(brokerLimit.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerLimit.brokerRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLimit.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerLimit.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-limit.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${brokerLimit.priority gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-limit.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(brokerLimit.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${brokerLimit.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-limit.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerLimit.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-limit.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerLimit.cargoClass == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLimit.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(brokerLimit.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${brokerLimit.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-limit.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerLimit.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-limit.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${brokerLimit.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-limit.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${brokerLimit.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-limit.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerLimit.statusCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLimit.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerLimit.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-limit.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(brokerLimit.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${brokerLimit.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-limit.rate-pct.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
