<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-shipment-list: liability shipment for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Shipment" />
</jsp:include>
<div class="qnm-page qnm-liability-shipment">
  <h1>Liability Shipment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Shipment no</th>
      <th>Liability ref</th>
      <th>Quantity</th>
      <th>Expiry date</th>
      <th>Voyage ref</th>
      <th>Vessel name</th>
      <th>Port of loading</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityShipmentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.shipmentNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${liabilityShipment.ratePct == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityShipment.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityShipment.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-shipment.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityShipment.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-shipment.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityShipment.ratePct == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityShipment.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(liabilityShipment.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${liabilityShipment.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-shipment.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(liabilityShipment.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${liabilityShipment.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-shipment.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityShipment.shipmentNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-shipment.shipment-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityShipment.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-shipment.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityShipment.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-shipment.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityShipment.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-shipment.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(liabilityShipment.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityShipment.cargoClass == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityShipment.cargoClass}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
