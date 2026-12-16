<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-clause-list: transit clause so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Clause" />
</jsp:include>
<div class="qnm-page qnm-transit-clause">
  <h1>Transit Clause</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Clause no</th>
      <th>Transit ref</th>
      <th>Surveyor ref</th>
      <th>Country code</th>
      <th>Tax amount</th>
      <th>Approved flag</th>
      <th>Priority</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitClauseList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.clauseNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.priority}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${transitClause.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-clause.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitClause.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-clause.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${transitClause.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-clause.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${transitClause.clauseNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-clause.clause-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(transitClause.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${transitClause.clauseNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-clause.clause-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitClause.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-clause.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitClause.approvedFlag == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitClause.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitClause.transitRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-clause.transit-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitClause.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitClause.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${transitClause.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-clause.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(transitClause.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${transitClause.transitRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-clause.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitClause.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-clause.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitClause.portOfLoading == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitClause.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitClause.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-clause.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${transitClause.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-clause.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(transitClause.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="clauseNo">Clause no</label>
    <input type="text" id="clauseNo" name="clauseNo" value="${fn:escapeXml(transitClause.clauseNo)}" />
    <span class="hint"><fmt:message key="hint.clause-no" /></span>
  </div>
  <c:if test="${transitClause.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-clause.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${transitClause.clauseNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-clause.clause-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitClause.transitRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-clause.transit-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
