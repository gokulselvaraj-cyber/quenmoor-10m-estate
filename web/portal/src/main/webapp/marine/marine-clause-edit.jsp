<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-clause-edit: marine clause when the surveyor report arrives --%>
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
  <div class="qnm-field">
    <label for="clauseNo">Clause no</label>
    <input type="text" id="clauseNo" name="clauseNo" value="${fn:escapeXml(marineClause.clauseNo)}" />
    <span class="hint"><fmt:message key="hint.clause-no" /></span>
  </div>
  <c:if test="${marineClause.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-clause.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${marineClause.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-clause.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineClause.netAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineClause.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(marineClause.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineClause.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${marineClause.clauseNo == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineClause.clauseNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineClause.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-clause.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${marineClause.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-clause.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${marineClause.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-clause.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineClause.createdBy == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineClause.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineClause.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-clause.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineClause.netAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineClause.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineClause.marineRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-clause.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineClause.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-clause.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineClause.portOfLoading == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineClause.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineClause.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-clause.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineClause.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-clause.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(marineClause.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(marineClause.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${marineClause.deductibleAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineClause.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
