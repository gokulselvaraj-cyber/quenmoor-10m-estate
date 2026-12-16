<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-payment-summary: offshore payment so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Payment" />
</jsp:include>
<div class="qnm-page qnm-offshore-payment">
  <h1>Offshore Payment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Payment no</th>
      <th>Offshore ref</th>
      <th>Sum insured</th>
      <th>Line count</th>
      <th>Insured name</th>
      <th>Voyage ref</th>
      <th>Treaty ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshorePaymentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.paymentNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${offshorePayment.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-payment.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePayment.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-payment.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshorePayment.lineCount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePayment.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshorePayment.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-payment.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePayment.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-payment.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(offshorePayment.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${offshorePayment.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-payment.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePayment.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-payment.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePayment.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-payment.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshorePayment.expiryDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePayment.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(offshorePayment.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(offshorePayment.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(offshorePayment.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(offshorePayment.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${offshorePayment.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-payment.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshorePayment.offshoreRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePayment.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshorePayment.treatyRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePayment.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(offshorePayment.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${offshorePayment.cargoClass == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePayment.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshorePayment.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-payment.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshorePayment.surveyorRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePayment.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshorePayment.approvedFlag == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePayment.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(offshorePayment.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${offshorePayment.paymentNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePayment.paymentNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshorePayment.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-payment.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePayment.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-payment.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePayment.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-payment.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshorePayment.sumInsured == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePayment.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshorePayment.paymentNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-payment.payment-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePayment.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-payment.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshorePayment.treatyRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePayment.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshorePayment.offshoreRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-payment.offshore-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePayment.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-payment.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePayment.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-payment.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePayment.paymentNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-payment.payment-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePayment.quantity gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-payment.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePayment.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-payment.sum-insured.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
