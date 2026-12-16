<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-offshore-reconciliation-list: emea offshore reconciliation when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Offshore Reconciliation" />
</jsp:include>
<div class="qnm-page qnm-emea-offshore-reconciliation">
  <h1>Emea Offshore Reconciliation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reconciliation no</th>
      <th>Offshore ref</th>
      <th>Sum insured</th>
      <th>Created by</th>
      <th>Effective date</th>
      <th>Gross weight kg</th>
      <th>Quantity</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaOffshoreReconciliationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reconciliationNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.quantity}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaOffshoreReconciliation.offshoreRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreReconciliation.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaOffshoreReconciliation.cancelledFlag == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreReconciliation.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reconciliationNo">Reconciliation no</label>
    <input type="text" id="reconciliationNo" name="reconciliationNo" value="${fn:escapeXml(emeaOffshoreReconciliation.reconciliationNo)}" />
    <span class="hint"><fmt:message key="hint.reconciliation-no" /></span>
  </div>
  <c:if test="${emeaOffshoreReconciliation.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-reconciliation.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(emeaOffshoreReconciliation.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaOffshoreReconciliation.sumInsured == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreReconciliation.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaOffshoreReconciliation.sumInsured == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreReconciliation.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(emeaOffshoreReconciliation.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${emeaOffshoreReconciliation.reconciliationNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-reconciliation.reconciliation-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreReconciliation.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-reconciliation.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reconciliationNo">Reconciliation no</label>
    <input type="text" id="reconciliationNo" name="reconciliationNo" value="${fn:escapeXml(emeaOffshoreReconciliation.reconciliationNo)}" />
    <span class="hint"><fmt:message key="hint.reconciliation-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(emeaOffshoreReconciliation.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${emeaOffshoreReconciliation.reconciliationNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-reconciliation.reconciliation-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreReconciliation.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-reconciliation.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreReconciliation.offshoreRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreReconciliation.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(emeaOffshoreReconciliation.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${emeaOffshoreReconciliation.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-reconciliation.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreReconciliation.reconciliationNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-reconciliation.reconciliation-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreReconciliation.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-reconciliation.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreReconciliation.quantity == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreReconciliation.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreReconciliation.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-reconciliation.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreReconciliation.offshoreRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreReconciliation.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreReconciliation.reconciliationNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-reconciliation.reconciliation-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreReconciliation.priority == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreReconciliation.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaOffshoreReconciliation.grossWeightKg == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreReconciliation.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaOffshoreReconciliation.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${emeaOffshoreReconciliation.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-reconciliation.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreReconciliation.offshoreRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-reconciliation.offshore-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreReconciliation.netAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreReconciliation.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(emeaOffshoreReconciliation.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
