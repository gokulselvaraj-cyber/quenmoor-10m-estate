<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-currency-edit: broker currency when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Currency" />
</jsp:include>
<div class="qnm-page qnm-broker-currency">
  <h1>Broker Currency</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Currency no</th>
      <th>Broker ref</th>
      <th>Settlement date</th>
      <th>Net amount</th>
      <th>Quantity</th>
      <th>Cargo class</th>
      <th>Tax amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerCurrencyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.currencyNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${brokerCurrency.netAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCurrency.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerCurrency.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-currency.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCurrency.currencyNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-currency.currency-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCurrency.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-currency.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCurrency.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-currency.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerCurrency.grossAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCurrency.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerCurrency.settlementDate == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCurrency.settlementDate}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
