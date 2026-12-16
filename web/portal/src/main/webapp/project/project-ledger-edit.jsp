<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-ledger-edit: project ledger ahead of the audit cut-off --%>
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
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(projectLedger.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${projectLedger.ledgerNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLedger.ledgerNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectLedger.createdBy == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLedger.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectLedger.priority gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-ledger.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectLedger.cancelledFlag == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLedger.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectLedger.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-ledger.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(projectLedger.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${projectLedger.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-ledger.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(projectLedger.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${projectLedger.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-ledger.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${projectLedger.projectRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-ledger.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectLedger.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-ledger.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${projectLedger.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-ledger.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${projectLedger.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-ledger.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(projectLedger.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(projectLedger.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(projectLedger.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${projectLedger.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-ledger.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(projectLedger.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${projectLedger.priority gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-ledger.priority.notice" />
    </div>
  </c:if>
  <c:if test="${projectLedger.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-ledger.project-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectLedger.sumInsured == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLedger.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectLedger.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-ledger.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${projectLedger.ledgerNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-ledger.ledger-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectLedger.grossAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLedger.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(projectLedger.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(projectLedger.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${projectLedger.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-ledger.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectLedger.cancelledFlag == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectLedger.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
