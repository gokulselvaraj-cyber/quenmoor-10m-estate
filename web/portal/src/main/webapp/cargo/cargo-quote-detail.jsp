<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-quote-detail: cargo quote after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Quote" />
</jsp:include>
<div class="qnm-page qnm-cargo-quote">
  <h1>Cargo Quote</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Quote no</th>
      <th>Cargo ref</th>
      <th>Country code</th>
      <th>Gross weight kg</th>
      <th>Container count</th>
      <th>Effective date</th>
      <th>Expiry date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoQuoteList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.quoteNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoQuote.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:if test="${cargoQuote.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-quote.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${cargoQuote.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-quote.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoQuote.grossWeightKg == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoQuote.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoQuote.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-quote.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoQuote.containerCount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoQuote.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoQuote.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-quote.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${cargoQuote.quoteNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-quote.quote-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoQuote.effectiveDate == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoQuote.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoQuote.quoteNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-quote.quote-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoQuote.cargoRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-quote.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoQuote.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-quote.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoQuote.effectiveDate == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoQuote.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(cargoQuote.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoQuote.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoQuote.quoteNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoQuote.quoteNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoQuote.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-quote.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(cargoQuote.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${cargoQuote.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-quote.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(cargoQuote.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(cargoQuote.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(cargoQuote.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(cargoQuote.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${cargoQuote.cargoRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-quote.cargo-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(cargoQuote.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(cargoQuote.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${cargoQuote.quoteNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-quote.quote-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(cargoQuote.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${cargoQuote.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-quote.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${cargoQuote.quoteNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-quote.quote-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoQuote.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-quote.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${cargoQuote.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-quote.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${cargoQuote.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-quote.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(cargoQuote.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${cargoQuote.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-quote.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(cargoQuote.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoQuote.cargoRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoQuote.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoQuote.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-quote.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoQuote.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-quote.deductible-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
