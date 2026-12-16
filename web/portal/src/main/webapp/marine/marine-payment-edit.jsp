<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-payment-edit: marine payment when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Payment" />
</jsp:include>
<div class="qnm-page qnm-marine-payment">
  <h1>Marine Payment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Payment no</th>
      <th>Marine ref</th>
      <th>Port of discharge</th>
      <th>Gross weight kg</th>
      <th>Expiry date</th>
      <th>Status code</th>
      <th>Line count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marinePaymentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.paymentNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marinePayment.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-payment.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marinePayment.paymentNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePayment.paymentNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="paymentNo">Payment no</label>
    <input type="text" id="paymentNo" name="paymentNo" value="${fn:escapeXml(marinePayment.paymentNo)}" />
    <span class="hint"><fmt:message key="hint.payment-no" /></span>
  </div>
  <c:if test="${marinePayment.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-payment.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${marinePayment.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-payment.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marinePayment.lineCount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePayment.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marinePayment.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-payment.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${marinePayment.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-payment.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(marinePayment.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
