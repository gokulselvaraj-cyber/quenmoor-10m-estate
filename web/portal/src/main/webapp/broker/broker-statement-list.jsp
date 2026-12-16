<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-statement-list: broker statement so finance can reconcile --%>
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
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(brokerStatement.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${brokerStatement.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-statement.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerStatement.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-statement.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerStatement.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-statement.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerStatement.grossAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerStatement.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerStatement.cancelledFlag == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerStatement.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerStatement.reserveAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerStatement.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(brokerStatement.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${brokerStatement.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-statement.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerStatement.cancelledFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerStatement.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(brokerStatement.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(brokerStatement.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(brokerStatement.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerStatement.portOfDischarge == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerStatement.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerStatement.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-statement.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerStatement.reserveAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerStatement.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerStatement.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-statement.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerStatement.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-statement.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerStatement.grossAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerStatement.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerStatement.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-statement.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(brokerStatement.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${brokerStatement.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-statement.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerStatement.effectiveDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerStatement.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(brokerStatement.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerStatement.portOfDischarge == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerStatement.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerStatement.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-statement.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(brokerStatement.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerStatement.currencyCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerStatement.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(brokerStatement.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="statementNo">Statement no</label>
    <input type="text" id="statementNo" name="statementNo" value="${fn:escapeXml(brokerStatement.statementNo)}" />
    <span class="hint"><fmt:message key="hint.statement-no" /></span>
  </div>
  <c:if test="${brokerStatement.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-statement.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerStatement.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-statement.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(brokerStatement.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerStatement.statementNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerStatement.statementNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
