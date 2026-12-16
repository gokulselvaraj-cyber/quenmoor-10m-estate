<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-quote-list: fleet quote for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Quote" />
</jsp:include>
<div class="qnm-page qnm-fleet-quote">
  <h1>Fleet Quote</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Quote no</th>
      <th>Fleet ref</th>
      <th>Line count</th>
      <th>Gross weight kg</th>
      <th>Updated ts</th>
      <th>Created ts</th>
      <th>Rate pct</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetQuoteList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.quoteNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${fleetQuote.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-quote.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${fleetQuote.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-quote.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${fleetQuote.quoteNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-quote.quote-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetQuote.lienFlag == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetQuote.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetQuote.quoteNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-quote.quote-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(fleetQuote.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${fleetQuote.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-quote.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(fleetQuote.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${fleetQuote.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-quote.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(fleetQuote.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${fleetQuote.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-quote.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(fleetQuote.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(fleetQuote.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetQuote.lienFlag == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetQuote.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetQuote.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(fleetQuote.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(fleetQuote.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${fleetQuote.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-quote.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetQuote.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-quote.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetQuote.grossWeightKg == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetQuote.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetQuote.updatedTs == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetQuote.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetQuote.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-quote.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${fleetQuote.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-quote.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${fleetQuote.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-quote.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${fleetQuote.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-quote.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(fleetQuote.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${fleetQuote.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-quote.gross-weight-kg.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
