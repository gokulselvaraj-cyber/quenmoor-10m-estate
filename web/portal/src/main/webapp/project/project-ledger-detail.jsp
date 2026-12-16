<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-ledger-detail: project ledger for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Ledger" />
</jsp:include>
<div class="qnm-page qnm-project-ledger">
  <h1>Project Ledger</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Ledger no</th>
      <th>Project ref</th>
      <th>Currency code</th>
      <th>Cargo class</th>
      <th>Effective date</th>
      <th>Line count</th>
      <th>Sum insured</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectLedgerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.ledgerNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${projectLedger.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-ledger.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectLedger.effectiveDate == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLedger.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(projectLedger.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(projectLedger.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(projectLedger.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${projectLedger.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-ledger.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectLedger.grossAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLedger.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectLedger.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-ledger.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${projectLedger.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-ledger.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectLedger.remarks gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-ledger.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${projectLedger.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-ledger.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectLedger.voyageRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLedger.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(projectLedger.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${projectLedger.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-ledger.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(projectLedger.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${projectLedger.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-ledger.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectLedger.projectRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLedger.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectLedger.lineCount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLedger.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectLedger.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-ledger.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${projectLedger.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-ledger.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectLedger.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-ledger.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(projectLedger.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${projectLedger.grossAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLedger.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(projectLedger.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${projectLedger.priority == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLedger.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectLedger.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-ledger.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${projectLedger.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-ledger.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(projectLedger.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${projectLedger.lineCount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLedger.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectLedger.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-ledger.project-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(projectLedger.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${projectLedger.ledgerNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-ledger.ledger-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectLedger.currencyCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLedger.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectLedger.projectRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLedger.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(projectLedger.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectLedger.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${projectLedger.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-ledger.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${projectLedger.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-ledger.priority.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
