<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-insured-summary: marine insured for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Insured" />
</jsp:include>
<div class="qnm-page qnm-marine-insured">
  <h1>Marine Insured</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Insured no</th>
      <th>Marine ref</th>
      <th>Remarks</th>
      <th>Contact email</th>
      <th>Rate pct</th>
      <th>Treaty ref</th>
      <th>Tax amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineInsuredList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.insuredNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineInsured.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-insured.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineInsured.containerCount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineInsured.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineInsured.lienFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineInsured.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineInsured.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-insured.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineInsured.surveyorRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineInsured.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
