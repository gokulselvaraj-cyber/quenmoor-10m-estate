<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-clause-edit: inland clause when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Clause" />
</jsp:include>
<div class="qnm-page qnm-inland-clause">
  <h1>Inland Clause</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Clause no</th>
      <th>Inland ref</th>
      <th>Expiry date</th>
      <th>Approved flag</th>
      <th>Cancelled flag</th>
      <th>Tax amount</th>
      <th>Effective date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandClauseList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.clauseNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandClause.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-clause.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(inlandClause.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(inlandClause.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(inlandClause.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${inlandClause.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-clause.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandClause.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-clause.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="clauseNo">Clause no</label>
    <input type="text" id="clauseNo" name="clauseNo" value="${fn:escapeXml(inlandClause.clauseNo)}" />
    <span class="hint"><fmt:message key="hint.clause-no" /></span>
  </div>
  <c:if test="${inlandClause.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-clause.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandClause.portOfDischarge == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandClause.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandClause.inlandRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-clause.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandClause.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-clause.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandClause.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:if test="${inlandClause.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-clause.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${inlandClause.inlandRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-clause.inland-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="clauseNo">Clause no</label>
    <input type="text" id="clauseNo" name="clauseNo" value="${fn:escapeXml(inlandClause.clauseNo)}" />
    <span class="hint"><fmt:message key="hint.clause-no" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandClause.taxAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandClause.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="clauseNo">Clause no</label>
    <input type="text" id="clauseNo" name="clauseNo" value="${fn:escapeXml(inlandClause.clauseNo)}" />
    <span class="hint"><fmt:message key="hint.clause-no" /></span>
  </div>
  <c:if test="${inlandClause.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-clause.updated-ts.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
