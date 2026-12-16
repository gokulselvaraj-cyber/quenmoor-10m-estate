<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-payment-search: storage payment ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Payment" />
</jsp:include>
<div class="qnm-page qnm-storage-payment">
  <h1>Storage Payment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Payment no</th>
      <th>Storage ref</th>
      <th>Voyage ref</th>
      <th>Created ts</th>
      <th>Insured name</th>
      <th>Net amount</th>
      <th>Effective date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storagePaymentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.paymentNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${storagePayment.voyageRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePayment.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storagePayment.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-payment.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${storagePayment.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-payment.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storagePayment.contactEmail == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePayment.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storagePayment.storageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-payment.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storagePayment.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-payment.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${storagePayment.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-payment.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${storagePayment.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-payment.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(storagePayment.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${storagePayment.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-payment.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${storagePayment.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-payment.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storagePayment.paymentNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePayment.paymentNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storagePayment.paymentNo == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePayment.paymentNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="paymentNo">Payment no</label>
    <input type="text" id="paymentNo" name="paymentNo" value="${fn:escapeXml(storagePayment.paymentNo)}" />
    <span class="hint"><fmt:message key="hint.payment-no" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
