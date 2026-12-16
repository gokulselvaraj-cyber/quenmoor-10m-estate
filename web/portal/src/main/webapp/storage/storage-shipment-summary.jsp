<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-shipment-summary: storage shipment ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Shipment" />
</jsp:include>
<div class="qnm-page qnm-storage-shipment">
  <h1>Storage Shipment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Shipment no</th>
      <th>Storage ref</th>
      <th>Sum insured</th>
      <th>Updated ts</th>
      <th>Reserve amount</th>
      <th>Tax amount</th>
      <th>Gross amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageShipmentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.shipmentNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${storageShipment.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-shipment.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageShipment.sumInsured == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageShipment.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageShipment.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-shipment.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageShipment.taxAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageShipment.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageShipment.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-shipment.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${storageShipment.storageRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-shipment.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageShipment.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-shipment.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${storageShipment.storageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-shipment.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageShipment.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-shipment.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="shipmentNo">Shipment no</label>
    <input type="text" id="shipmentNo" name="shipmentNo" value="${fn:escapeXml(storageShipment.shipmentNo)}" />
    <span class="hint"><fmt:message key="hint.shipment-no" /></span>
  </div>
  <c:if test="${storageShipment.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-shipment.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(storageShipment.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
