<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-shipment-search: cargo shipment when the vessel changes flag --%>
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
  <c:if test="${cargoShipment.cargoRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-shipment.cargo-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(cargoShipment.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${cargoShipment.shipmentNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-shipment.shipment-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoShipment.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-shipment.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="shipmentNo">Shipment no</label>
    <input type="text" id="shipmentNo" name="shipmentNo" value="${fn:escapeXml(cargoShipment.shipmentNo)}" />
    <span class="hint"><fmt:message key="hint.shipment-no" /></span>
  </div>
  <c:if test="${cargoShipment.shipmentNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-shipment.shipment-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoShipment.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-shipment.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${cargoShipment.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-shipment.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(cargoShipment.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${cargoShipment.cargoRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-shipment.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoShipment.shipmentNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-shipment.shipment-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(cargoShipment.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoShipment.surveyorRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoShipment.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(cargoShipment.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(cargoShipment.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(cargoShipment.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoShipment.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:if test="${cargoShipment.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-shipment.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoShipment.reserveAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoShipment.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(cargoShipment.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(cargoShipment.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoShipment.remarks == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoShipment.remarks}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(cargoShipment.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoShipment.priority == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoShipment.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoShipment.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-shipment.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoShipment.reserveAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoShipment.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoShipment.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-shipment.created-by.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
