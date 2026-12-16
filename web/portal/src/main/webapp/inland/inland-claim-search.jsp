<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-claim-search: inland claim for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Claim" />
</jsp:include>
<div class="qnm-page qnm-inland-claim">
  <h1>Inland Claim</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Claim no</th>
      <th>Inland ref</th>
      <th>Effective date</th>
      <th>Created ts</th>
      <th>Gross weight kg</th>
      <th>Sum insured</th>
      <th>Treaty ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandClaimList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.claimNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandClaim.claimNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-claim.claim-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandClaim.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-claim.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandClaim.grossWeightKg == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandClaim.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandClaim.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-claim.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${inlandClaim.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-claim.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${inlandClaim.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-claim.created-ts.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
