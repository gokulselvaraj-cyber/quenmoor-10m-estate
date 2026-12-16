<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-statement-search: broker statement so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Statement" />
</jsp:include>
<div class="qnm-page qnm-broker-statement">
  <h1>Broker Statement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Statement no</th>
      <th>Broker ref</th>
      <th>Effective date</th>
      <th>Rate pct</th>
      <th>Treaty ref</th>
      <th>Gross amount</th>
      <th>Cancelled flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerStatementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.statementNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(brokerStatement.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerStatement.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${brokerStatement.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-statement.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerStatement.brokerRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerStatement.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerStatement.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-statement.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${brokerStatement.statementNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-statement.statement-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerStatement.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-statement.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerStatement.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-statement.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statementNo">Statement no</label>
    <input type="text" id="statementNo" name="statementNo" value="${fn:escapeXml(brokerStatement.statementNo)}" />
    <span class="hint"><fmt:message key="hint.statement-no" /></span>
  </div>
  <c:if test="${brokerStatement.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-statement.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerStatement.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-statement.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerStatement.currencyCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerStatement.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerStatement.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-statement.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${brokerStatement.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-statement.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerStatement.reserveAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerStatement.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(brokerStatement.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${brokerStatement.statementNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-statement.statement-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerStatement.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-statement.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${brokerStatement.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-statement.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(brokerStatement.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(brokerStatement.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${brokerStatement.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-statement.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerStatement.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-statement.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerStatement.statementNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-statement.statement-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerStatement.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-statement.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerStatement.statementNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-statement.statement-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerStatement.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-statement.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerStatement.cancelledFlag == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerStatement.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
