<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-excess-detail: project excess for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Excess" />
</jsp:include>
<div class="qnm-page qnm-project-excess">
  <h1>Project Excess</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Excess no</th>
      <th>Project ref</th>
      <th>Rate pct</th>
      <th>Approved flag</th>
      <th>Container count</th>
      <th>Reserve amount</th>
      <th>Sum insured</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectExcessList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.excessNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(projectExcess.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(projectExcess.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(projectExcess.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${projectExcess.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-excess.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectExcess.excessNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExcess.excessNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectExcess.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-excess.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${projectExcess.excessNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-excess.excess-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectExcess.statusCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExcess.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectExcess.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-excess.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${projectExcess.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-excess.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectExcess.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-excess.rate-pct.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
