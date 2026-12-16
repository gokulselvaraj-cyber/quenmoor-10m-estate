<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-quote-search: offshore quote for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Quote" />
</jsp:include>
<div class="qnm-page qnm-offshore-quote">
  <h1>Offshore Quote</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Quote no</th>
      <th>Offshore ref</th>
      <th>Deductible amount</th>
      <th>Vessel name</th>
      <th>Insured name</th>
      <th>Approved flag</th>
      <th>Sum insured</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreQuoteList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.quoteNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(offshoreQuote.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(offshoreQuote.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${offshoreQuote.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-quote.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreQuote.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-quote.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreQuote.quantity gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-quote.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreQuote.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-quote.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreQuote.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-quote.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreQuote.effectiveDate == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreQuote.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreQuote.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-quote.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(offshoreQuote.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${offshoreQuote.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-quote.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreQuote.portOfDischarge == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreQuote.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreQuote.sumInsured == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreQuote.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreQuote.quantity gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-quote.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quoteNo">Quote no</label>
    <input type="text" id="quoteNo" name="quoteNo" value="${fn:escapeXml(offshoreQuote.quoteNo)}" />
    <span class="hint"><fmt:message key="hint.quote-no" /></span>
  </div>
  <c:if test="${offshoreQuote.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-quote.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreQuote.approvedFlag == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreQuote.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreQuote.effectiveDate == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreQuote.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreQuote.offshoreRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-quote.offshore-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(offshoreQuote.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${offshoreQuote.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-quote.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(offshoreQuote.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreQuote.deductibleAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreQuote.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreQuote.quoteNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-quote.quote-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreQuote.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-quote.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreQuote.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-quote.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreQuote.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-quote.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(offshoreQuote.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
