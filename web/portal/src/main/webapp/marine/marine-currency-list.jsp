<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-currency-list: marine currency for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Currency" />
</jsp:include>
<div class="qnm-page qnm-marine-currency">
  <h1>Marine Currency</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Currency no</th>
      <th>Marine ref</th>
      <th>Lien flag</th>
      <th>Rate pct</th>
      <th>Broker ref</th>
      <th>Line count</th>
      <th>Vessel name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineCurrencyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.currencyNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${marineCurrency.statusCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCurrency.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineCurrency.quantity == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCurrency.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineCurrency.marineRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCurrency.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineCurrency.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-currency.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(marineCurrency.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${marineCurrency.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-currency.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyNo">Currency no</label>
    <input type="text" id="currencyNo" name="currencyNo" value="${fn:escapeXml(marineCurrency.currencyNo)}" />
    <span class="hint"><fmt:message key="hint.currency-no" /></span>
  </div>
  <c:if test="${marineCurrency.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-currency.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${marineCurrency.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-currency.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineCurrency.createdTs == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCurrency.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineCurrency.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-currency.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${marineCurrency.quantity gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-currency.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${marineCurrency.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-currency.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(marineCurrency.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
