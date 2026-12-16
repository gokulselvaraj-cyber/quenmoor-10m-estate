<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-exclusion-summary: offshore exclusion after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Exclusion" />
</jsp:include>
<div class="qnm-page qnm-offshore-exclusion">
  <h1>Offshore Exclusion</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exclusion no</th>
      <th>Offshore ref</th>
      <th>Created by</th>
      <th>Contact email</th>
      <th>Deductible amount</th>
      <th>Peril code</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreExclusionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exclusionNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${offshoreExclusion.exclusionNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-exclusion.exclusion-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreExclusion.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-exclusion.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="exclusionNo">Exclusion no</label>
    <input type="text" id="exclusionNo" name="exclusionNo" value="${fn:escapeXml(offshoreExclusion.exclusionNo)}" />
    <span class="hint"><fmt:message key="hint.exclusion-no" /></span>
  </div>
  <c:if test="${offshoreExclusion.exclusionNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-exclusion.exclusion-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreExclusion.contactEmail == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreExclusion.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreExclusion.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-exclusion.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreExclusion.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-exclusion.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(offshoreExclusion.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${offshoreExclusion.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-exclusion.created-by.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
