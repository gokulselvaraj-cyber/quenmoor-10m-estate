<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-shipment-detail: cargo shipment for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Shipment" />
</jsp:include>
<div class="qnm-page qnm-cargo-shipment">
  <h1>Cargo Shipment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Shipment no</th>
      <th>Cargo ref</th>
      <th>Lien flag</th>
      <th>Created by</th>
      <th>Reserve amount</th>
      <th>Container count</th>
      <th>Priority</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoShipmentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.shipmentNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.priority}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${cargoShipment.cargoRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoShipment.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoShipment.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-shipment.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${cargoShipment.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-shipment.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoShipment.createdBy == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoShipment.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoShipment.reserveAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoShipment.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoShipment.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-shipment.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoShipment.lienFlag == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoShipment.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoShipment.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-shipment.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoShipment.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-shipment.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${cargoShipment.cargoRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-shipment.cargo-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="shipmentNo">Shipment no</label>
    <input type="text" id="shipmentNo" name="shipmentNo" value="${fn:escapeXml(cargoShipment.shipmentNo)}" />
    <span class="hint"><fmt:message key="hint.shipment-no" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoShipment.surveyorRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoShipment.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
