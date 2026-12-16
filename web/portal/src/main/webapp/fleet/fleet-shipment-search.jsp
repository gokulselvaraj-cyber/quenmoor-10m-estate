<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-shipment-search: fleet shipment ahead of the audit cut-off --%>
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
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(fleetShipment.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${fleetShipment.fleetRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-shipment.fleet-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetShipment.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-shipment.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetShipment.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-shipment.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${fleetShipment.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-shipment.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${fleetShipment.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-shipment.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(fleetShipment.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetShipment.netAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetShipment.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetShipment.contactEmail == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetShipment.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(fleetShipment.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${fleetShipment.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-shipment.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(fleetShipment.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${fleetShipment.shipmentNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-shipment.shipment-no.notice" />
    </div>
  </c:if>
  <c:if test="${fleetShipment.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-shipment.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetShipment.lineCount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetShipment.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetShipment.lienFlag == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetShipment.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetShipment.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-shipment.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(fleetShipment.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${fleetShipment.shipmentNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-shipment.shipment-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(fleetShipment.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${fleetShipment.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-shipment.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${fleetShipment.fleetRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-shipment.fleet-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(fleetShipment.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetShipment.updatedTs == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetShipment.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetShipment.surveyorRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetShipment.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetShipment.fleetRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-shipment.fleet-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetShipment.updatedTs == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetShipment.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetShipment.fleetRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-shipment.fleet-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetShipment.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-shipment.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(fleetShipment.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetShipment.lineCount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetShipment.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(fleetShipment.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetShipment.contactEmail == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetShipment.contactEmail}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
