<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-clause-search: project clause for the monthly bordereau --%>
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
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(projectClause.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(projectClause.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${projectClause.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-clause.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectClause.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${projectClause.projectRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-clause.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectClause.clauseNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-clause.clause-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectClause.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-clause.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectClause.reserveAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectClause.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(projectClause.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(projectClause.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${projectClause.projectRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectClause.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectClause.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-clause.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="clauseNo">Clause no</label>
    <input type="text" id="clauseNo" name="clauseNo" value="${fn:escapeXml(projectClause.clauseNo)}" />
    <span class="hint"><fmt:message key="hint.clause-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(projectClause.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(projectClause.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(projectClause.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(projectClause.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(projectClause.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${projectClause.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-clause.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="clauseNo">Clause no</label>
    <input type="text" id="clauseNo" name="clauseNo" value="${fn:escapeXml(projectClause.clauseNo)}" />
    <span class="hint"><fmt:message key="hint.clause-no" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
