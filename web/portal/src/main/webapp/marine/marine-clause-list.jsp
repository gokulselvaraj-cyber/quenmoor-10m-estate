<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-clause-list: marine clause when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Clause" />
</jsp:include>
<div class="qnm-page qnm-marine-clause">
  <h1>Marine Clause</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Clause no</th>
      <th>Marine ref</th>
      <th>Port of loading</th>
      <th>Created ts</th>
      <th>Net amount</th>
      <th>Treaty ref</th>
      <th>Gross weight kg</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineClauseList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.clauseNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineClause.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-clause.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(marineClause.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(marineClause.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(marineClause.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${marineClause.marineRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-clause.marine-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineClause.clauseNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineClause.clauseNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineClause.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-clause.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(marineClause.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${marineClause.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-clause.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineClause.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-clause.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineClause.treatyRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineClause.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineClause.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-clause.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="clauseNo">Clause no</label>
    <input type="text" id="clauseNo" name="clauseNo" value="${fn:escapeXml(marineClause.clauseNo)}" />
    <span class="hint"><fmt:message key="hint.clause-no" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
