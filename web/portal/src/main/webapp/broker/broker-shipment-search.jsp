<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-shipment-search: broker shipment once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Shipment" />
</jsp:include>
<div class="qnm-page qnm-broker-shipment">
  <h1>Broker Shipment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Shipment no</th>
      <th>Broker ref</th>
      <th>Peril code</th>
      <th>Surveyor ref</th>
      <th>Cancelled flag</th>
      <th>Priority</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerShipmentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.shipmentNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${brokerShipment.taxAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerShipment.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(brokerShipment.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${brokerShipment.priority gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-shipment.priority.notice" />
    </div>
  </c:if>
  <c:if test="${brokerShipment.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-shipment.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${brokerShipment.shipmentNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-shipment.shipment-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerShipment.shipmentNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerShipment.shipmentNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerShipment.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-shipment.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerShipment.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-shipment.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${brokerShipment.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-shipment.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerShipment.priority gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-shipment.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(brokerShipment.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${brokerShipment.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-shipment.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerShipment.shipmentNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerShipment.shipmentNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerShipment.cancelledFlag == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerShipment.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(brokerShipment.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(brokerShipment.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerShipment.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${brokerShipment.priority gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-shipment.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="shipmentNo">Shipment no</label>
    <input type="text" id="shipmentNo" name="shipmentNo" value="${fn:escapeXml(brokerShipment.shipmentNo)}" />
    <span class="hint"><fmt:message key="hint.shipment-no" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerShipment.surveyorRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerShipment.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
