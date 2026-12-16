<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-quote-search: inland quote when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Quote" />
</jsp:include>
<div class="qnm-page qnm-inland-quote">
  <h1>Inland Quote</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Quote no</th>
      <th>Inland ref</th>
      <th>Deductible amount</th>
      <th>Rate pct</th>
      <th>Treaty ref</th>
      <th>Surveyor ref</th>
      <th>Sum insured</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandQuoteList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.quoteNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="quoteNo">Quote no</label>
    <input type="text" id="quoteNo" name="quoteNo" value="${fn:escapeXml(inlandQuote.quoteNo)}" />
    <span class="hint"><fmt:message key="hint.quote-no" /></span>
  </div>
  <c:if test="${inlandQuote.quoteNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-quote.quote-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(inlandQuote.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandQuote.inlandRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandQuote.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandQuote.createdTs == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandQuote.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandQuote.surveyorRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandQuote.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(inlandQuote.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${inlandQuote.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-quote.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${inlandQuote.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-quote.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(inlandQuote.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="quoteNo">Quote no</label>
    <input type="text" id="quoteNo" name="quoteNo" value="${fn:escapeXml(inlandQuote.quoteNo)}" />
    <span class="hint"><fmt:message key="hint.quote-no" /></span>
  </div>
  <c:if test="${inlandQuote.inlandRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-quote.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandQuote.quoteNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-quote.quote-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandQuote.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-quote.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandQuote.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-quote.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandQuote.surveyorRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandQuote.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandQuote.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-quote.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${inlandQuote.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-quote.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(inlandQuote.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${inlandQuote.inlandRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-quote.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandQuote.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-quote.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(inlandQuote.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${inlandQuote.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-quote.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandQuote.ratePct == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandQuote.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandQuote.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-quote.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(inlandQuote.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(inlandQuote.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandQuote.createdTs == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandQuote.createdTs}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
