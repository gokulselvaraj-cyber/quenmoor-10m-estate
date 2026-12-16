<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-payment-search: hull payment for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Payment" />
</jsp:include>
<div class="qnm-page qnm-hull-payment">
  <h1>Hull Payment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Payment no</th>
      <th>Hull ref</th>
      <th>Port of discharge</th>
      <th>Line count</th>
      <th>Lien flag</th>
      <th>Vessel name</th>
      <th>Gross amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullPaymentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.paymentNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${hullPayment.paymentNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-payment.payment-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullPayment.paymentNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-payment.payment-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(hullPayment.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${hullPayment.grossWeightKg == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPayment.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullPayment.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-payment.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${hullPayment.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-payment.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullPayment.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="paymentNo">Payment no</label>
    <input type="text" id="paymentNo" name="paymentNo" value="${fn:escapeXml(hullPayment.paymentNo)}" />
    <span class="hint"><fmt:message key="hint.payment-no" /></span>
  </div>
  <c:if test="${hullPayment.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-payment.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${hullPayment.hullRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-payment.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullPayment.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-payment.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(hullPayment.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${hullPayment.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-payment.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(hullPayment.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${hullPayment.paymentNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPayment.paymentNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullPayment.hullRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPayment.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullPayment.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-payment.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${hullPayment.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-payment.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${hullPayment.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-payment.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullPayment.grossAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPayment.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullPayment.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-payment.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${hullPayment.paymentNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-payment.payment-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(hullPayment.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${hullPayment.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-payment.hull-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullPayment.lienFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPayment.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(hullPayment.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(hullPayment.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(hullPayment.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(hullPayment.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${hullPayment.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-payment.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(hullPayment.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${hullPayment.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-payment.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullPayment.grossWeightKg == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPayment.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(hullPayment.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${hullPayment.paymentNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-payment.payment-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
