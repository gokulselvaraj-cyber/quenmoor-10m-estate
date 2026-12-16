<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-statement-search: offshore statement after the broker amends the slip --%>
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
  <c:choose>
    <c:when test="${offshoreStatement.offshoreRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreStatement.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(offshoreStatement.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${offshoreStatement.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-statement.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(offshoreStatement.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${offshoreStatement.statementNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-statement.statement-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreStatement.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-statement.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(offshoreStatement.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreStatement.priority == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreStatement.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreStatement.priority == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreStatement.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreStatement.priority gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-statement.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(offshoreStatement.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreStatement.statementNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreStatement.statementNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreStatement.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-statement.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(offshoreStatement.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${offshoreStatement.statementNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-statement.statement-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreStatement.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-statement.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreStatement.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-statement.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(offshoreStatement.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${offshoreStatement.remarks gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-statement.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreStatement.offshoreRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreStatement.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreStatement.offshoreRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-statement.offshore-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(offshoreStatement.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(offshoreStatement.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreStatement.lineCount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreStatement.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreStatement.statementNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-statement.statement-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreStatement.remarks gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-statement.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreStatement.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-statement.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(offshoreStatement.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreStatement.updatedTs == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreStatement.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreStatement.updatedTs == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreStatement.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreStatement.statementNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreStatement.statementNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(offshoreStatement.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreStatement.grossWeightKg == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreStatement.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreStatement.grossWeightKg == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreStatement.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
