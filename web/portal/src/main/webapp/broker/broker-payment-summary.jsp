<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-payment-summary: broker payment once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Payment" />
</jsp:include>
<div class="qnm-page qnm-broker-payment">
  <h1>Broker Payment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Payment no</th>
      <th>Broker ref</th>
      <th>Port of loading</th>
      <th>Quantity</th>
      <th>Insured name</th>
      <th>Settlement date</th>
      <th>Updated ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerPaymentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.paymentNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerPayment.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-payment.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(brokerPayment.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(brokerPayment.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${brokerPayment.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-payment.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPayment.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-payment.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPayment.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-payment.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(brokerPayment.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(brokerPayment.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${brokerPayment.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-payment.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPayment.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-payment.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPayment.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-payment.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPayment.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-payment.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(brokerPayment.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="paymentNo">Payment no</label>
    <input type="text" id="paymentNo" name="paymentNo" value="${fn:escapeXml(brokerPayment.paymentNo)}" />
    <span class="hint"><fmt:message key="hint.payment-no" /></span>
  </div>
  <c:if test="${brokerPayment.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-payment.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPayment.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-payment.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPayment.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-payment.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPayment.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-payment.broker-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
