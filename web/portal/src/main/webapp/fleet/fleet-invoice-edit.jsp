<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-invoice-edit: fleet invoice once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Invoice" />
</jsp:include>
<div class="qnm-page qnm-fleet-invoice">
  <h1>Fleet Invoice</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Invoice no</th>
      <th>Fleet ref</th>
      <th>Reserve amount</th>
      <th>Sum insured</th>
      <th>Gross amount</th>
      <th>Approved flag</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetInvoiceList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.invoiceNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(fleetInvoice.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${fleetInvoice.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-invoice.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetInvoice.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-invoice.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${fleetInvoice.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-invoice.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${fleetInvoice.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-invoice.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetInvoice.grossAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInvoice.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetInvoice.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-invoice.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${fleetInvoice.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-invoice.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetInvoice.countryCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInvoice.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetInvoice.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-invoice.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${fleetInvoice.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-invoice.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(fleetInvoice.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
