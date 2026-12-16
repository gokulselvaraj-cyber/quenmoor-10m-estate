<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-shipment-list: inland shipment for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Shipment" />
</jsp:include>
<div class="qnm-page qnm-inland-shipment">
  <h1>Inland Shipment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Shipment no</th>
      <th>Inland ref</th>
      <th>Lien flag</th>
      <th>Priority</th>
      <th>Broker ref</th>
      <th>Cargo class</th>
      <th>Port of discharge</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandShipmentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.shipmentNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${inlandShipment.countryCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandShipment.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandShipment.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-shipment.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${inlandShipment.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-shipment.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(inlandShipment.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandShipment.countryCode == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandShipment.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandShipment.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-shipment.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandShipment.priority == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandShipment.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandShipment.priority == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandShipment.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandShipment.priority gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-shipment.priority.notice" />
    </div>
  </c:if>
  <c:if test="${inlandShipment.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-shipment.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(inlandShipment.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandShipment.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(inlandShipment.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandShipment.cargoClass == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandShipment.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(inlandShipment.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${inlandShipment.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-shipment.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${inlandShipment.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-shipment.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(inlandShipment.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandShipment.cancelledFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandShipment.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandShipment.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-shipment.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${inlandShipment.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-shipment.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(inlandShipment.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="shipmentNo">Shipment no</label>
    <input type="text" id="shipmentNo" name="shipmentNo" value="${fn:escapeXml(inlandShipment.shipmentNo)}" />
    <span class="hint"><fmt:message key="hint.shipment-no" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandShipment.cargoClass == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandShipment.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(inlandShipment.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandShipment.priority == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandShipment.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandShipment.priority == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandShipment.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandShipment.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-shipment.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandShipment.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-shipment.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${inlandShipment.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-shipment.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandShipment.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:if test="${inlandShipment.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-shipment.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandShipment.cancelledFlag == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandShipment.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
