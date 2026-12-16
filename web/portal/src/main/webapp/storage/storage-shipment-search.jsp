<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-shipment-search: storage shipment for the nightly close --%>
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
  <c:if test="${storageShipment.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-shipment.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${storageShipment.shipmentNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-shipment.shipment-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(storageShipment.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${storageShipment.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-shipment.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageShipment.shipmentNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageShipment.shipmentNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageShipment.storageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-shipment.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageShipment.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-shipment.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(storageShipment.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(storageShipment.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${storageShipment.storageRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageShipment.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageShipment.lienFlag == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageShipment.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageShipment.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-shipment.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageShipment.countryCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageShipment.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageShipment.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-shipment.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(storageShipment.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${storageShipment.updatedTs == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageShipment.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageShipment.lienFlag == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageShipment.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageShipment.storageRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-shipment.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(storageShipment.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
