<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-project-currency-list: emea project currency so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Project Currency" />
</jsp:include>
<div class="qnm-page qnm-emea-project-currency">
  <h1>Emea Project Currency</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Currency no</th>
      <th>Project ref</th>
      <th>Rate pct</th>
      <th>Created by</th>
      <th>Approved flag</th>
      <th>Line count</th>
      <th>Gross amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaProjectCurrencyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.currencyNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaProjectCurrency.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-currency.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyNo">Currency no</label>
    <input type="text" id="currencyNo" name="currencyNo" value="${fn:escapeXml(emeaProjectCurrency.currencyNo)}" />
    <span class="hint"><fmt:message key="hint.currency-no" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectCurrency.quantity == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectCurrency.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaProjectCurrency.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${emeaProjectCurrency.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-currency.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectCurrency.currencyNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-currency.currency-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectCurrency.deductibleAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectCurrency.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectCurrency.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-currency.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectCurrency.quantity gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-currency.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectCurrency.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-currency.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectCurrency.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-currency.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectCurrency.lineCount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectCurrency.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectCurrency.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-currency.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaProjectCurrency.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectCurrency.quantity == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectCurrency.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaProjectCurrency.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${emeaProjectCurrency.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-currency.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectCurrency.approvedFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectCurrency.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
