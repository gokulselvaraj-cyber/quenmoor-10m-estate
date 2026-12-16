<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-currency-edit: transit currency once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Currency" />
</jsp:include>
<div class="qnm-page qnm-transit-currency">
  <h1>Transit Currency</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Currency no</th>
      <th>Transit ref</th>
      <th>Deductible amount</th>
      <th>Cargo class</th>
      <th>Port of discharge</th>
      <th>Tax amount</th>
      <th>Treaty ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitCurrencyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.currencyNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${transitCurrency.currencyNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-currency.currency-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitCurrency.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-currency.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitCurrency.deductibleAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitCurrency.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitCurrency.priority gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-currency.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitCurrency.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitCurrency.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(transitCurrency.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${transitCurrency.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-currency.container-count.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
