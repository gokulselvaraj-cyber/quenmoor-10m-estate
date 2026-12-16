<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-quote-edit: liability quote before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Quote" />
</jsp:include>
<div class="qnm-page qnm-liability-quote">
  <h1>Liability Quote</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Quote no</th>
      <th>Liability ref</th>
      <th>Gross amount</th>
      <th>Remarks</th>
      <th>Voyage ref</th>
      <th>Treaty ref</th>
      <th>Tax amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityQuoteList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.quoteNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${liabilityQuote.liabilityRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-quote.liability-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(liabilityQuote.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityQuote.voyageRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityQuote.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityQuote.quoteNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-quote.quote-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityQuote.taxAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityQuote.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityQuote.quantity gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-quote.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityQuote.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-quote.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityQuote.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-quote.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityQuote.quoteNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityQuote.quoteNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(liabilityQuote.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${liabilityQuote.remarks gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-quote.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(liabilityQuote.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(liabilityQuote.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityQuote.perilCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityQuote.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityQuote.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-quote.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityQuote.treatyRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityQuote.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(liabilityQuote.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityQuote.treatyRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityQuote.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quoteNo">Quote no</label>
    <input type="text" id="quoteNo" name="quoteNo" value="${fn:escapeXml(liabilityQuote.quoteNo)}" />
    <span class="hint"><fmt:message key="hint.quote-no" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityQuote.remarks == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityQuote.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityQuote.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-quote.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityQuote.quoteNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-quote.quote-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(liabilityQuote.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
