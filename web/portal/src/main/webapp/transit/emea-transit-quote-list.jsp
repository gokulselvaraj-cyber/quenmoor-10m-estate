<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-transit-quote-list: emea transit quote before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Transit Quote" />
</jsp:include>
<div class="qnm-page qnm-emea-transit-quote">
  <h1>Emea Transit Quote</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Quote no</th>
      <th>Transit ref</th>
      <th>Voyage ref</th>
      <th>Cargo class</th>
      <th>Country code</th>
      <th>Peril code</th>
      <th>Quantity</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaTransitQuoteList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.quoteNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.quantity}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="quoteNo">Quote no</label>
    <input type="text" id="quoteNo" name="quoteNo" value="${fn:escapeXml(emeaTransitQuote.quoteNo)}" />
    <span class="hint"><fmt:message key="hint.quote-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaTransitQuote.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaTransitQuote.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${emeaTransitQuote.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-quote.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitQuote.quantity == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitQuote.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quoteNo">Quote no</label>
    <input type="text" id="quoteNo" name="quoteNo" value="${fn:escapeXml(emeaTransitQuote.quoteNo)}" />
    <span class="hint"><fmt:message key="hint.quote-no" /></span>
  </div>
  <c:if test="${emeaTransitQuote.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-quote.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitQuote.quoteNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-quote.quote-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(emeaTransitQuote.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaTransitQuote.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaTransitQuote.quoteNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitQuote.quoteNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitQuote.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-quote.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(emeaTransitQuote.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaTransitQuote.quantity == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitQuote.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(emeaTransitQuote.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${emeaTransitQuote.priority gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-quote.priority.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitQuote.priority gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-quote.priority.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitQuote.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-quote.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitQuote.transitRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-quote.transit-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitQuote.expiryDate == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitQuote.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitQuote.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-quote.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(emeaTransitQuote.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(emeaTransitQuote.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(emeaTransitQuote.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaTransitQuote.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${emeaTransitQuote.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-quote.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(emeaTransitQuote.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${emeaTransitQuote.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-quote.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaTransitQuote.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(emeaTransitQuote.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${emeaTransitQuote.priority gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-quote.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaTransitQuote.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaTransitQuote.transitRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitQuote.transitRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
