<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-marine-statement-list: emea marine statement when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Marine Statement" />
</jsp:include>
<div class="qnm-page qnm-emea-marine-statement">
  <h1>Emea Marine Statement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Statement no</th>
      <th>Marine ref</th>
      <th>Surveyor ref</th>
      <th>Rate pct</th>
      <th>Currency code</th>
      <th>Quantity</th>
      <th>Created by</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaMarineStatementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.statementNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaMarineStatement.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-statement.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(emeaMarineStatement.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(emeaMarineStatement.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaMarineStatement.surveyorRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineStatement.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaMarineStatement.marineRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineStatement.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineStatement.marineRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-statement.marine-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statementNo">Statement no</label>
    <input type="text" id="statementNo" name="statementNo" value="${fn:escapeXml(emeaMarineStatement.statementNo)}" />
    <span class="hint"><fmt:message key="hint.statement-no" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaMarineStatement.priority == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineStatement.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaMarineStatement.statementNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineStatement.statementNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineStatement.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-statement.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(emeaMarineStatement.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${emeaMarineStatement.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-statement.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineStatement.marineRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-statement.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineStatement.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-statement.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(emeaMarineStatement.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaMarineStatement.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(emeaMarineStatement.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${emeaMarineStatement.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-statement.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineStatement.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-statement.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineStatement.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-statement.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineStatement.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-statement.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(emeaMarineStatement.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(emeaMarineStatement.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(emeaMarineStatement.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${emeaMarineStatement.statementNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-statement.statement-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(emeaMarineStatement.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${emeaMarineStatement.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-statement.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineStatement.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-statement.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineStatement.taxAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineStatement.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(emeaMarineStatement.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaMarineStatement.taxAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineStatement.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineStatement.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-statement.settlement-date.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
