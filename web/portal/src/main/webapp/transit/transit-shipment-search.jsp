<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-shipment-search: transit shipment after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Shipment" />
</jsp:include>
<div class="qnm-page qnm-transit-shipment">
  <h1>Transit Shipment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Shipment no</th>
      <th>Transit ref</th>
      <th>Vessel name</th>
      <th>Sum insured</th>
      <th>Expiry date</th>
      <th>Rate pct</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitShipmentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.shipmentNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${transitShipment.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-shipment.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitShipment.transitRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitShipment.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(transitShipment.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="shipmentNo">Shipment no</label>
    <input type="text" id="shipmentNo" name="shipmentNo" value="${fn:escapeXml(transitShipment.shipmentNo)}" />
    <span class="hint"><fmt:message key="hint.shipment-no" /></span>
  </div>
  <c:if test="${transitShipment.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-shipment.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitShipment.priority == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitShipment.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitShipment.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-shipment.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${transitShipment.transitRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-shipment.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitShipment.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-shipment.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${transitShipment.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-shipment.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(transitShipment.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${transitShipment.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-shipment.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${transitShipment.transitRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-shipment.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitShipment.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-shipment.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitShipment.ratePct == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitShipment.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(transitShipment.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${transitShipment.deductibleAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitShipment.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitShipment.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-shipment.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitShipment.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-shipment.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitShipment.ratePct == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitShipment.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitShipment.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-shipment.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${transitShipment.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-shipment.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${transitShipment.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-shipment.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitShipment.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-shipment.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitShipment.transitRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-shipment.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitShipment.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-shipment.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${transitShipment.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-shipment.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(transitShipment.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${transitShipment.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-shipment.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${transitShipment.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-shipment.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${transitShipment.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-shipment.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitShipment.shipmentNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitShipment.shipmentNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitShipment.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-shipment.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(transitShipment.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(transitShipment.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${transitShipment.expiryDate == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitShipment.expiryDate}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
