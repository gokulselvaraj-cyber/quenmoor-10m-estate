<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-quote-detail: broker quote after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Quote" />
</jsp:include>
<div class="qnm-page qnm-broker-quote">
  <h1>Broker Quote</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Quote no</th>
      <th>Broker ref</th>
      <th>Effective date</th>
      <th>Reserve amount</th>
      <th>Treaty ref</th>
      <th>Gross amount</th>
      <th>Priority</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerQuoteList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.quoteNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.priority}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerQuote.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-quote.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(brokerQuote.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(brokerQuote.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerQuote.reserveAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerQuote.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerQuote.quoteNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-quote.quote-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerQuote.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-quote.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerQuote.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-quote.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerQuote.grossAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerQuote.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerQuote.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-quote.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerQuote.perilCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerQuote.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerQuote.priority == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerQuote.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerQuote.quoteNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-quote.quote-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerQuote.perilCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerQuote.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerQuote.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-quote.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerQuote.quoteNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerQuote.quoteNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(brokerQuote.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
