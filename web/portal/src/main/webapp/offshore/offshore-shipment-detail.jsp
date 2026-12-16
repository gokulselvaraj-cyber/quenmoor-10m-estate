<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-shipment-detail: offshore shipment before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Shipment" />
</jsp:include>
<div class="qnm-page qnm-offshore-shipment">
  <h1>Offshore Shipment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Shipment no</th>
      <th>Offshore ref</th>
      <th>Updated ts</th>
      <th>Remarks</th>
      <th>Currency code</th>
      <th>Line count</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreShipmentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.shipmentNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(offshoreShipment.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreShipment.contactEmail == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreShipment.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreShipment.shipmentNo == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreShipment.shipmentNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(offshoreShipment.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${offshoreShipment.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-shipment.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreShipment.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-shipment.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(offshoreShipment.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreShipment.portOfLoading == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreShipment.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreShipment.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-shipment.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreShipment.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-shipment.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(offshoreShipment.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(offshoreShipment.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${offshoreShipment.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-shipment.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreShipment.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-shipment.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreShipment.settlementDate == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreShipment.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreShipment.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-shipment.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreShipment.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-shipment.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(offshoreShipment.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${offshoreShipment.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-shipment.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreShipment.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-shipment.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(offshoreShipment.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(offshoreShipment.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${offshoreShipment.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-shipment.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreShipment.updatedTs == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreShipment.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(offshoreShipment.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreShipment.settlementDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreShipment.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(offshoreShipment.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${offshoreShipment.offshoreRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-shipment.offshore-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreShipment.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-shipment.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreShipment.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-shipment.line-count.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
