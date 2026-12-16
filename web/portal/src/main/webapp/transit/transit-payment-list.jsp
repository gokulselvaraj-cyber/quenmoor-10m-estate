<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-payment-list: transit payment for the claims handler queue --%>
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
  <c:if test="${transitPayment.transitRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-payment.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitPayment.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-payment.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${transitPayment.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-payment.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${transitPayment.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-payment.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${transitPayment.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-payment.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${transitPayment.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-payment.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${transitPayment.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-payment.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitPayment.paymentNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPayment.paymentNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitPayment.createdTs == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPayment.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitPayment.transitRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPayment.transitRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
