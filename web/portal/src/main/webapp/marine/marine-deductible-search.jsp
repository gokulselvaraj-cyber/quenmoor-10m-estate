<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-deductible-search: marine deductible before it reaches the ledger --%>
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
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(marineDeductible.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${marineDeductible.lineCount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDeductible.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineDeductible.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-deductible.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(marineDeductible.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(marineDeductible.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${marineDeductible.cancelledFlag == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDeductible.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineDeductible.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-deductible.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineDeductible.marineRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDeductible.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineDeductible.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-deductible.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineDeductible.deductibleNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDeductible.deductibleNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineDeductible.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-deductible.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineDeductible.createdTs == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDeductible.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(marineDeductible.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${marineDeductible.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-deductible.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${marineDeductible.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-deductible.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(marineDeductible.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${marineDeductible.portOfDischarge == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDeductible.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
