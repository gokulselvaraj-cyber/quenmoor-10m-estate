<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-clause-list: inland clause when the surveyor report arrives --%>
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
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(inlandClause.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${inlandClause.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-clause.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${inlandClause.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-clause.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(inlandClause.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${inlandClause.clauseNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-clause.clause-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(inlandClause.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(inlandClause.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandClause.inlandRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandClause.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandClause.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-clause.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandClause.updatedTs == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandClause.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(inlandClause.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandClause.expiryDate == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandClause.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandClause.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-clause.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${inlandClause.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-clause.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandClause.expiryDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandClause.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandClause.inlandRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-clause.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandClause.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-clause.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandClause.clauseNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandClause.clauseNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandClause.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-clause.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(inlandClause.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandClause.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:if test="${inlandClause.inlandRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-clause.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandClause.clauseNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-clause.clause-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(inlandClause.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandClause.voyageRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandClause.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandClause.approvedFlag == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandClause.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandClause.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-clause.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${inlandClause.inlandRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-clause.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandClause.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-clause.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(inlandClause.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="clauseNo">Clause no</label>
    <input type="text" id="clauseNo" name="clauseNo" value="${fn:escapeXml(inlandClause.clauseNo)}" />
    <span class="hint"><fmt:message key="hint.clause-no" /></span>
  </div>
  <c:if test="${inlandClause.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-clause.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${inlandClause.inlandRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-clause.inland-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
