<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-clause-search: transit clause for the monthly bordereau --%>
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
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(transitClause.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(transitClause.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitClause.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${transitClause.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-clause.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitClause.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-clause.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitClause.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-clause.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitClause.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-clause.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(transitClause.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${transitClause.approvedFlag == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitClause.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitClause.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${transitClause.priority == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitClause.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitClause.priority gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-clause.priority.notice" />
    </div>
  </c:if>
  <c:if test="${transitClause.priority gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-clause.priority.notice" />
    </div>
  </c:if>
  <c:if test="${transitClause.clauseNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-clause.clause-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitClause.approvedFlag == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitClause.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitClause.clauseNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitClause.clauseNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitClause.clauseNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitClause.clauseNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitClause.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-clause.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${transitClause.clauseNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-clause.clause-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitClause.portOfLoading == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitClause.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitClause.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-clause.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(transitClause.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${transitClause.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-clause.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${transitClause.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-clause.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(transitClause.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${transitClause.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-clause.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitClause.portOfLoading == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitClause.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitClause.clauseNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-clause.clause-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitClause.expiryDate == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitClause.expiryDate}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
