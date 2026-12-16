<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-payment-edit: transit payment when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Payment" />
</jsp:include>
<div class="qnm-page qnm-transit-payment">
  <h1>Transit Payment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Payment no</th>
      <th>Transit ref</th>
      <th>Broker ref</th>
      <th>Reserve amount</th>
      <th>Port of discharge</th>
      <th>Created by</th>
      <th>Voyage ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitPaymentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.paymentNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${transitPayment.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-payment.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${transitPayment.paymentNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-payment.payment-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitPayment.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${transitPayment.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-payment.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(transitPayment.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${transitPayment.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-payment.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${transitPayment.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-payment.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${transitPayment.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-payment.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${transitPayment.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-payment.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(transitPayment.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${transitPayment.effectiveDate == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPayment.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitPayment.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-payment.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${transitPayment.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-payment.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${transitPayment.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-payment.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(transitPayment.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(transitPayment.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(transitPayment.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${transitPayment.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-payment.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(transitPayment.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${transitPayment.reserveAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPayment.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitPayment.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-payment.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${transitPayment.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-payment.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${transitPayment.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-payment.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(transitPayment.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(transitPayment.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${transitPayment.reserveAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPayment.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitPayment.voyageRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPayment.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitPayment.grossWeightKg == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPayment.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitPayment.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-payment.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitPayment.reserveAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPayment.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitPayment.paymentNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-payment.payment-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitPayment.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-payment.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="paymentNo">Payment no</label>
    <input type="text" id="paymentNo" name="paymentNo" value="${fn:escapeXml(transitPayment.paymentNo)}" />
    <span class="hint"><fmt:message key="hint.payment-no" /></span>
  </div>
  <c:if test="${transitPayment.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-payment.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(transitPayment.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${transitPayment.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-payment.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitPayment.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${transitPayment.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-payment.reserve-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
