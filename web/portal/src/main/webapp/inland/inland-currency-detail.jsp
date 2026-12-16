<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-currency-detail: inland currency when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Currency" />
</jsp:include>
<div class="qnm-page qnm-inland-currency">
  <h1>Inland Currency</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Currency no</th>
      <th>Inland ref</th>
      <th>Effective date</th>
      <th>Currency code</th>
      <th>Rate pct</th>
      <th>Contact email</th>
      <th>Tax amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandCurrencyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.currencyNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandCurrency.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-currency.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCurrency.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-currency.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCurrency.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-currency.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCurrency.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-currency.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCurrency.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-currency.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCurrency.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-currency.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandCurrency.grossWeightKg == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCurrency.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandCurrency.effectiveDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCurrency.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCurrency.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-currency.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCurrency.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-currency.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(inlandCurrency.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${inlandCurrency.inlandRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-currency.inland-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyNo">Currency no</label>
    <input type="text" id="currencyNo" name="currencyNo" value="${fn:escapeXml(inlandCurrency.currencyNo)}" />
    <span class="hint"><fmt:message key="hint.currency-no" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
