<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-clause-search: liability clause when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Clause" />
</jsp:include>
<div class="qnm-page qnm-liability-clause">
  <h1>Liability Clause</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Clause no</th>
      <th>Liability ref</th>
      <th>Sum insured</th>
      <th>Treaty ref</th>
      <th>Reserve amount</th>
      <th>Currency code</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityClauseList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.clauseNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${liabilityClause.insuredName == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityClause.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityClause.insuredName == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityClause.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityClause.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-clause.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityClause.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-clause.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityClause.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-clause.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityClause.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-clause.treaty-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
