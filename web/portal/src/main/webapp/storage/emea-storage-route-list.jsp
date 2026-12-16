<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-storage-route-list: emea storage route after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Storage Route" />
</jsp:include>
<div class="qnm-page qnm-emea-storage-route">
  <h1>Emea Storage Route</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Route no</th>
      <th>Storage ref</th>
      <th>Gross weight kg</th>
      <th>Gross amount</th>
      <th>Deductible amount</th>
      <th>Port of loading</th>
      <th>Treaty ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaStorageRouteList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.routeNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaStorageRoute.grossAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageRoute.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(emeaStorageRoute.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(emeaStorageRoute.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStorageRoute.grossAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageRoute.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(emeaStorageRoute.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${emeaStorageRoute.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-route.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageRoute.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-route.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(emeaStorageRoute.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${emeaStorageRoute.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-route.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(emeaStorageRoute.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(emeaStorageRoute.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${emeaStorageRoute.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-route.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaStorageRoute.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${emeaStorageRoute.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-route.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageRoute.storageRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageRoute.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageRoute.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-route.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(emeaStorageRoute.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${emeaStorageRoute.routeNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-route.route-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(emeaStorageRoute.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(emeaStorageRoute.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${emeaStorageRoute.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-route.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(emeaStorageRoute.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${emeaStorageRoute.routeNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-route.route-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageRoute.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-route.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageRoute.quantity == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageRoute.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(emeaStorageRoute.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(emeaStorageRoute.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStorageRoute.grossAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageRoute.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(emeaStorageRoute.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(emeaStorageRoute.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${emeaStorageRoute.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-route.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(emeaStorageRoute.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStorageRoute.routeNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageRoute.routeNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaStorageRoute.grossAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageRoute.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageRoute.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-route.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageRoute.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-route.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(emeaStorageRoute.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${emeaStorageRoute.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-route.lien-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
