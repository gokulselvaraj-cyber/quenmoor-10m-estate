<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-offshore-quote-list: emea offshore quote for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Offshore Quote" />
</jsp:include>
<div class="qnm-page qnm-emea-offshore-quote">
  <h1>Emea Offshore Quote</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Quote no</th>
      <th>Offshore ref</th>
      <th>Currency code</th>
      <th>Quantity</th>
      <th>Approved flag</th>
      <th>Surveyor ref</th>
      <th>Updated ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaOffshoreQuoteList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.quoteNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaOffshoreQuote.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-quote.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(emeaOffshoreQuote.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaOffshoreQuote.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaOffshoreQuote.surveyorRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreQuote.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreQuote.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-quote.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreQuote.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-quote.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreQuote.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-quote.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreQuote.quoteNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-quote.quote-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreQuote.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-quote.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreQuote.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-quote.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(emeaOffshoreQuote.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaOffshoreQuote.quoteNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreQuote.quoteNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
