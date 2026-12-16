<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-payment-edit: project payment when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Payment" />
</jsp:include>
<div class="qnm-page qnm-project-payment">
  <h1>Project Payment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Payment no</th>
      <th>Project ref</th>
      <th>Broker ref</th>
      <th>Tax amount</th>
      <th>Expiry date</th>
      <th>Net amount</th>
      <th>Rate pct</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectPaymentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.paymentNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="paymentNo">Payment no</label>
    <input type="text" id="paymentNo" name="paymentNo" value="${fn:escapeXml(projectPayment.paymentNo)}" />
    <span class="hint"><fmt:message key="hint.payment-no" /></span>
  </div>
  <c:if test="${projectPayment.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-payment.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectPayment.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-payment.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectPayment.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${projectPayment.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-payment.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectPayment.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-payment.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(projectPayment.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(projectPayment.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="paymentNo">Payment no</label>
    <input type="text" id="paymentNo" name="paymentNo" value="${fn:escapeXml(projectPayment.paymentNo)}" />
    <span class="hint"><fmt:message key="hint.payment-no" /></span>
  </div>
  <c:if test="${projectPayment.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-payment.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectPayment.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-payment.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectPayment.netAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPayment.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectPayment.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-payment.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectPayment.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-payment.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectPayment.paymentNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-payment.payment-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
