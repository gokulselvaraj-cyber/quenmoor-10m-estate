<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-exclusion-detail: liability exclusion when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Exclusion" />
</jsp:include>
<div class="qnm-page qnm-liability-exclusion">
  <h1>Liability Exclusion</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exclusion no</th>
      <th>Liability ref</th>
      <th>Rate pct</th>
      <th>Cancelled flag</th>
      <th>Updated ts</th>
      <th>Settlement date</th>
      <th>Port of loading</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityExclusionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exclusionNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${liabilityExclusion.reserveAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityExclusion.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityExclusion.liabilityRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-exclusion.liability-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityExclusion.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-exclusion.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityExclusion.treatyRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityExclusion.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityExclusion.liabilityRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-exclusion.liability-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityExclusion.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-exclusion.rate-pct.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
