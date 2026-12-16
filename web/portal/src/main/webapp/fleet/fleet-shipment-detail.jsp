<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-shipment-detail: fleet shipment once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Shipment" />
</jsp:include>
<div class="qnm-page qnm-fleet-shipment">
  <h1>Fleet Shipment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Shipment no</th>
      <th>Fleet ref</th>
      <th>Surveyor ref</th>
      <th>Lien flag</th>
      <th>Status code</th>
      <th>Tax amount</th>
      <th>Port of loading</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetShipmentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.shipmentNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="shipmentNo">Shipment no</label>
    <input type="text" id="shipmentNo" name="shipmentNo" value="${fn:escapeXml(fleetShipment.shipmentNo)}" />
    <span class="hint"><fmt:message key="hint.shipment-no" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetShipment.lienFlag == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetShipment.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(fleetShipment.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(fleetShipment.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${fleetShipment.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-shipment.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${fleetShipment.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-shipment.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetShipment.statusCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetShipment.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetShipment.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-shipment.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(fleetShipment.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetShipment.shipmentNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetShipment.shipmentNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(fleetShipment.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${fleetShipment.fleetRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-shipment.fleet-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(fleetShipment.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(fleetShipment.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${fleetShipment.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-shipment.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetShipment.shipmentNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-shipment.shipment-no.notice" />
    </div>
  </c:if>
  <c:if test="${fleetShipment.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-shipment.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetShipment.netAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetShipment.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetShipment.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-shipment.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetShipment.updatedTs == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetShipment.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(fleetShipment.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${fleetShipment.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-shipment.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${fleetShipment.fleetRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-shipment.fleet-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetShipment.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-shipment.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(fleetShipment.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${fleetShipment.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-shipment.surveyor-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
