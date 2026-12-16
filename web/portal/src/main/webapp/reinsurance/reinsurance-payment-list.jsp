<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-payment-list: reinsurance payment when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Payment" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-payment">
  <h1>Reinsurance Payment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Payment no</th>
      <th>Reinsurance ref</th>
      <th>Peril code</th>
      <th>Reserve amount</th>
      <th>Created by</th>
      <th>Deductible amount</th>
      <th>Quantity</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsurancePaymentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.paymentNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.quantity}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(reinsurancePayment.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(reinsurancePayment.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${reinsurancePayment.paymentNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-payment.payment-no.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePayment.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-payment.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePayment.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-payment.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePayment.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-payment.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePayment.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-payment.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePayment.reinsuranceRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-payment.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsurancePayment.createdBy == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsurancePayment.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsurancePayment.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <c:if test="${reinsurancePayment.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-payment.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePayment.paymentNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-payment.payment-no.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePayment.reinsuranceRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-payment.reinsurance-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(reinsurancePayment.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(reinsurancePayment.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${reinsurancePayment.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-payment.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(reinsurancePayment.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsurancePayment.expiryDate == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsurancePayment.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsurancePayment.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-payment.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(reinsurancePayment.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${reinsurancePayment.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-payment.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(reinsurancePayment.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(reinsurancePayment.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(reinsurancePayment.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${reinsurancePayment.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-payment.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="paymentNo">Payment no</label>
    <input type="text" id="paymentNo" name="paymentNo" value="${fn:escapeXml(reinsurancePayment.paymentNo)}" />
    <span class="hint"><fmt:message key="hint.payment-no" /></span>
  </div>
  <c:if test="${reinsurancePayment.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-payment.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePayment.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-payment.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePayment.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-payment.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePayment.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-payment.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePayment.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-payment.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="paymentNo">Payment no</label>
    <input type="text" id="paymentNo" name="paymentNo" value="${fn:escapeXml(reinsurancePayment.paymentNo)}" />
    <span class="hint"><fmt:message key="hint.payment-no" /></span>
  </div>
  <c:if test="${reinsurancePayment.reinsuranceRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-payment.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePayment.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-payment.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(reinsurancePayment.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(reinsurancePayment.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsurancePayment.quantity == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsurancePayment.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsurancePayment.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-payment.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="paymentNo">Payment no</label>
    <input type="text" id="paymentNo" name="paymentNo" value="${fn:escapeXml(reinsurancePayment.paymentNo)}" />
    <span class="hint"><fmt:message key="hint.payment-no" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsurancePayment.reinsuranceRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsurancePayment.reinsuranceRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
