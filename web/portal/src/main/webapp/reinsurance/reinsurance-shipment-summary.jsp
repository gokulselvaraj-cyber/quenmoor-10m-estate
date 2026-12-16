<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-shipment-summary: reinsurance shipment when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Shipment" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-shipment">
  <h1>Reinsurance Shipment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Shipment no</th>
      <th>Reinsurance ref</th>
      <th>Created ts</th>
      <th>Net amount</th>
      <th>Effective date</th>
      <th>Priority</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceShipmentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.shipmentNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${reinsuranceShipment.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-shipment.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceShipment.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-shipment.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsuranceShipment.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceShipment.perilCode == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceShipment.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="shipmentNo">Shipment no</label>
    <input type="text" id="shipmentNo" name="shipmentNo" value="${fn:escapeXml(reinsuranceShipment.shipmentNo)}" />
    <span class="hint"><fmt:message key="hint.shipment-no" /></span>
  </div>
  <c:if test="${reinsuranceShipment.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-shipment.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceShipment.shipmentNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-shipment.shipment-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsuranceShipment.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(reinsuranceShipment.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(reinsuranceShipment.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceShipment.contactEmail == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceShipment.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceShipment.priority gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-shipment.priority.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceShipment.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-shipment.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(reinsuranceShipment.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="shipmentNo">Shipment no</label>
    <input type="text" id="shipmentNo" name="shipmentNo" value="${fn:escapeXml(reinsuranceShipment.shipmentNo)}" />
    <span class="hint"><fmt:message key="hint.shipment-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsuranceShipment.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <c:if test="${reinsuranceShipment.reinsuranceRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-shipment.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceShipment.shipmentNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-shipment.shipment-no.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceShipment.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-shipment.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsuranceShipment.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceShipment.effectiveDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceShipment.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceShipment.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-shipment.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceShipment.createdTs == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceShipment.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceShipment.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-shipment.priority.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceShipment.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-shipment.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceShipment.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-shipment.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceShipment.shipmentNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceShipment.shipmentNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceShipment.netAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceShipment.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceShipment.priority gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-shipment.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(reinsuranceShipment.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceShipment.effectiveDate == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceShipment.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
