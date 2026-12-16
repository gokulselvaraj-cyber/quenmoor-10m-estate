<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-statement-edit: offshore statement for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Statement" />
</jsp:include>
<div class="qnm-page qnm-offshore-statement">
  <h1>Offshore Statement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Statement no</th>
      <th>Offshore ref</th>
      <th>Updated ts</th>
      <th>Remarks</th>
      <th>Created ts</th>
      <th>Priority</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreStatementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.statementNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${offshoreStatement.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-statement.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreStatement.grossWeightKg == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreStatement.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreStatement.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-statement.priority.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreStatement.priority gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-statement.priority.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreStatement.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-statement.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreStatement.offshoreRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-statement.offshore-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(offshoreStatement.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="statementNo">Statement no</label>
    <input type="text" id="statementNo" name="statementNo" value="${fn:escapeXml(offshoreStatement.statementNo)}" />
    <span class="hint"><fmt:message key="hint.statement-no" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
