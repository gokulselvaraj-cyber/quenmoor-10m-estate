<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-deductible-list: marine deductible when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Deductible" />
</jsp:include>
<div class="qnm-page qnm-marine-deductible">
  <h1>Marine Deductible</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Deductible no</th>
      <th>Marine ref</th>
      <th>Created by</th>
      <th>Created ts</th>
      <th>Line count</th>
      <th>Sum insured</th>
      <th>Updated ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineDeductibleList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.deductibleNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineDeductible.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-deductible.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${marineDeductible.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-deductible.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineDeductible.sumInsured == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDeductible.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineDeductible.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-deductible.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${marineDeductible.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-deductible.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marineDeductible.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${marineDeductible.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-deductible.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineDeductible.insuredName == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDeductible.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(marineDeductible.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
