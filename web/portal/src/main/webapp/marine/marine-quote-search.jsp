<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-quote-search: marine quote for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Quote" />
</jsp:include>
<div class="qnm-page qnm-marine-quote">
  <h1>Marine Quote</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Quote no</th>
      <th>Marine ref</th>
      <th>Quantity</th>
      <th>Reserve amount</th>
      <th>Country code</th>
      <th>Net amount</th>
      <th>Cargo class</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineQuoteList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.quoteNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineQuote.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-quote.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(marineQuote.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${marineQuote.marineRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineQuote.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineQuote.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-quote.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(marineQuote.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${marineQuote.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-quote.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineQuote.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-quote.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineQuote.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(marineQuote.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${marineQuote.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-quote.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineQuote.reserveAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineQuote.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineQuote.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-quote.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${marineQuote.quoteNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-quote.quote-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineQuote.netAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineQuote.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineQuote.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-quote.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marineQuote.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(marineQuote.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${marineQuote.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-quote.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${marineQuote.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-quote.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${marineQuote.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-quote.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineQuote.settlementDate == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineQuote.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quoteNo">Quote no</label>
    <input type="text" id="quoteNo" name="quoteNo" value="${fn:escapeXml(marineQuote.quoteNo)}" />
    <span class="hint"><fmt:message key="hint.quote-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(marineQuote.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${marineQuote.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-quote.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineQuote.marineRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineQuote.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineQuote.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${marineQuote.statusCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineQuote.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineQuote.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-quote.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineQuote.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-quote.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marineQuote.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${marineQuote.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-quote.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineQuote.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-quote.country-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
