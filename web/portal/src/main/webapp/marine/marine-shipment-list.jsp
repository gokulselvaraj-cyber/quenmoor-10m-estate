<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-shipment-list: marine shipment for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Shipment" />
</jsp:include>
<div class="qnm-page qnm-marine-shipment">
  <h1>Marine Shipment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Shipment no</th>
      <th>Marine ref</th>
      <th>Priority</th>
      <th>Sum insured</th>
      <th>Gross amount</th>
      <th>Broker ref</th>
      <th>Approved flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineShipmentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.shipmentNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineShipment.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-shipment.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(marineShipment.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(marineShipment.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${marineShipment.approvedFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineShipment.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(marineShipment.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${marineShipment.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-shipment.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${marineShipment.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-shipment.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${marineShipment.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-shipment.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineShipment.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-shipment.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineShipment.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-shipment.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineShipment.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-shipment.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineShipment.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-shipment.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(marineShipment.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="shipmentNo">Shipment no</label>
    <input type="text" id="shipmentNo" name="shipmentNo" value="${fn:escapeXml(marineShipment.shipmentNo)}" />
    <span class="hint"><fmt:message key="hint.shipment-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(marineShipment.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${marineShipment.perilCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineShipment.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineShipment.remarks == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineShipment.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineShipment.remarks gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-shipment.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(marineShipment.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${marineShipment.marineRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineShipment.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(marineShipment.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(marineShipment.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${marineShipment.shipmentNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-shipment.shipment-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(marineShipment.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(marineShipment.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${marineShipment.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-shipment.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(marineShipment.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${marineShipment.grossAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineShipment.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(marineShipment.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(marineShipment.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${marineShipment.shipmentNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-shipment.shipment-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineShipment.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-shipment.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineShipment.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
