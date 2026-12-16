<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-currency-list: reinsurance currency so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Currency" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-currency">
  <h1>Reinsurance Currency</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Currency no</th>
      <th>Reinsurance ref</th>
      <th>Treaty ref</th>
      <th>Updated ts</th>
      <th>Settlement date</th>
      <th>Priority</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceCurrencyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.currencyNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(reinsuranceCurrency.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${reinsuranceCurrency.currencyNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-currency.currency-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(reinsuranceCurrency.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(reinsuranceCurrency.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(reinsuranceCurrency.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyNo">Currency no</label>
    <input type="text" id="currencyNo" name="currencyNo" value="${fn:escapeXml(reinsuranceCurrency.currencyNo)}" />
    <span class="hint"><fmt:message key="hint.currency-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(reinsuranceCurrency.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${reinsuranceCurrency.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-currency.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceCurrency.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-currency.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceCurrency.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-currency.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsuranceCurrency.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceCurrency.settlementDate == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCurrency.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceCurrency.priority == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCurrency.priority}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(reinsuranceCurrency.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceCurrency.voyageRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCurrency.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(reinsuranceCurrency.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceCurrency.updatedTs == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCurrency.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsuranceCurrency.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(reinsuranceCurrency.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
