<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-route-search: storage route so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Route" />
</jsp:include>
<div class="qnm-page qnm-storage-route">
  <h1>Storage Route</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Route no</th>
      <th>Storage ref</th>
      <th>Gross amount</th>
      <th>Port of discharge</th>
      <th>Reserve amount</th>
      <th>Broker ref</th>
      <th>Updated ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageRouteList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.routeNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${storageRoute.countryCode == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRoute.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(storageRoute.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${storageRoute.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-route.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${storageRoute.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-route.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageRoute.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRoute.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageRoute.reserveAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRoute.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageRoute.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-route.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${storageRoute.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-route.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(storageRoute.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${storageRoute.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-route.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(storageRoute.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${storageRoute.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-route.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageRoute.updatedTs == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRoute.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(storageRoute.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${storageRoute.grossWeightKg == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRoute.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(storageRoute.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(storageRoute.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${storageRoute.storageRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-route.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageRoute.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-route.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(storageRoute.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${storageRoute.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-route.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(storageRoute.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${storageRoute.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-route.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(storageRoute.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(storageRoute.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${storageRoute.storageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-route.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(storageRoute.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${storageRoute.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-route.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageRoute.updatedTs == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRoute.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageRoute.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${storageRoute.grossWeightKg == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRoute.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
