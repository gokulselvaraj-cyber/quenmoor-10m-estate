<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-offshore-statement-list: emea offshore statement for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Offshore Statement" />
</jsp:include>
<div class="qnm-page qnm-emea-offshore-statement">
  <h1>Emea Offshore Statement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Statement no</th>
      <th>Offshore ref</th>
      <th>Tax amount</th>
      <th>Gross amount</th>
      <th>Created ts</th>
      <th>Deductible amount</th>
      <th>Updated ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaOffshoreStatementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.statementNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaOffshoreStatement.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaOffshoreStatement.grossAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreStatement.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreStatement.statementNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-statement.statement-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreStatement.statementNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-statement.statement-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreStatement.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-statement.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreStatement.statementNo == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreStatement.statementNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreStatement.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-statement.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreStatement.deductibleAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreStatement.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaOffshoreStatement.sumInsured == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreStatement.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaOffshoreStatement.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaOffshoreStatement.voyageRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreStatement.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaOffshoreStatement.createdTs == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreStatement.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreStatement.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-statement.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreStatement.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-statement.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreStatement.sumInsured == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreStatement.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreStatement.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-statement.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreStatement.contactEmail == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreStatement.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreStatement.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-statement.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreStatement.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-statement.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(emeaOffshoreStatement.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${emeaOffshoreStatement.offshoreRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-statement.offshore-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreStatement.sumInsured == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreStatement.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreStatement.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-statement.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreStatement.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-statement.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreStatement.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-statement.gross-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
