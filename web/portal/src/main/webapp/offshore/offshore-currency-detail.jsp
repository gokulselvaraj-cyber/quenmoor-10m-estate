<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-currency-detail: offshore currency for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Currency" />
</jsp:include>
<div class="qnm-page qnm-offshore-currency">
  <h1>Offshore Currency</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Currency no</th>
      <th>Offshore ref</th>
      <th>Country code</th>
      <th>Line count</th>
      <th>Broker ref</th>
      <th>Voyage ref</th>
      <th>Treaty ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreCurrencyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.currencyNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${offshoreCurrency.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-currency.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCurrency.quantity gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-currency.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCurrency.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-currency.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(offshoreCurrency.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(offshoreCurrency.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${offshoreCurrency.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-currency.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(offshoreCurrency.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyNo">Currency no</label>
    <input type="text" id="currencyNo" name="currencyNo" value="${fn:escapeXml(offshoreCurrency.currencyNo)}" />
    <span class="hint"><fmt:message key="hint.currency-no" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
