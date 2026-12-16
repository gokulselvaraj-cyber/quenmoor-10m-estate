<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-shipment-detail: transit shipment for the nightly close --%>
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
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(transitShipment.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${transitShipment.priority == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitShipment.priority}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitShipment.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="shipmentNo">Shipment no</label>
    <input type="text" id="shipmentNo" name="shipmentNo" value="${fn:escapeXml(transitShipment.shipmentNo)}" />
    <span class="hint"><fmt:message key="hint.shipment-no" /></span>
  </div>
  <c:if test="${transitShipment.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-shipment.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitShipment.priority gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-shipment.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitShipment.cargoClass == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitShipment.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitShipment.statusCode == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitShipment.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitShipment.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-shipment.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${transitShipment.priority gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-shipment.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="shipmentNo">Shipment no</label>
    <input type="text" id="shipmentNo" name="shipmentNo" value="${fn:escapeXml(transitShipment.shipmentNo)}" />
    <span class="hint"><fmt:message key="hint.shipment-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(transitShipment.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${transitShipment.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-shipment.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitShipment.expiryDate == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitShipment.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitShipment.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-shipment.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitShipment.shipmentNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitShipment.shipmentNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(transitShipment.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(transitShipment.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(transitShipment.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(transitShipment.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${transitShipment.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-shipment.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${transitShipment.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-shipment.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(transitShipment.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${transitShipment.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-shipment.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(transitShipment.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(transitShipment.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(transitShipment.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="shipmentNo">Shipment no</label>
    <input type="text" id="shipmentNo" name="shipmentNo" value="${fn:escapeXml(transitShipment.shipmentNo)}" />
    <span class="hint"><fmt:message key="hint.shipment-no" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
