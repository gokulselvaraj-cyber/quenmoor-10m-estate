<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-clause-edit: project clause before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Clause" />
</jsp:include>
<div class="qnm-page qnm-project-clause">
  <h1>Project Clause</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Clause no</th>
      <th>Project ref</th>
      <th>Gross weight kg</th>
      <th>Expiry date</th>
      <th>Currency code</th>
      <th>Reserve amount</th>
      <th>Settlement date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectClauseList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.clauseNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(projectClause.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${projectClause.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-clause.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectClause.expiryDate == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectClause.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectClause.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-clause.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectClause.grossWeightKg == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectClause.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectClause.clauseNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-clause.clause-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectClause.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-clause.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectClause.priority gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-clause.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(projectClause.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="clauseNo">Clause no</label>
    <input type="text" id="clauseNo" name="clauseNo" value="${fn:escapeXml(projectClause.clauseNo)}" />
    <span class="hint"><fmt:message key="hint.clause-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(projectClause.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${projectClause.settlementDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectClause.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectClause.createdBy == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectClause.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectClause.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-clause.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectClause.currencyCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectClause.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="clauseNo">Clause no</label>
    <input type="text" id="clauseNo" name="clauseNo" value="${fn:escapeXml(projectClause.clauseNo)}" />
    <span class="hint"><fmt:message key="hint.clause-no" /></span>
  </div>
  <c:if test="${projectClause.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-clause.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectClause.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-clause.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectClause.priority gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-clause.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(projectClause.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${projectClause.settlementDate == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectClause.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectClause.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-clause.priority.notice" />
    </div>
  </c:if>
  <c:if test="${projectClause.projectRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-clause.project-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectClause.settlementDate == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectClause.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(projectClause.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${projectClause.reserveAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectClause.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectClause.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-clause.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectClause.clauseNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectClause.clauseNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(projectClause.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${projectClause.priority gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-clause.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(projectClause.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(projectClause.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(projectClause.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
