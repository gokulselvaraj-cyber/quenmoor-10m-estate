<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-liability-reconciliation-list: emea liability reconciliation once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Liability Reconciliation" />
</jsp:include>
<div class="qnm-page qnm-emea-liability-reconciliation">
  <h1>Emea Liability Reconciliation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reconciliation no</th>
      <th>Liability ref</th>
      <th>Sum insured</th>
      <th>Line count</th>
      <th>Status code</th>
      <th>Quantity</th>
      <th>Expiry date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaLiabilityReconciliationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reconciliationNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaLiabilityReconciliation.liabilityRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-reconciliation.liability-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilityReconciliation.contactEmail == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityReconciliation.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(emeaLiabilityReconciliation.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${emeaLiabilityReconciliation.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-reconciliation.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityReconciliation.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-reconciliation.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilityReconciliation.expiryDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityReconciliation.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaLiabilityReconciliation.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-reconciliation.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilityReconciliation.sumInsured == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityReconciliation.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaLiabilityReconciliation.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaLiabilityReconciliation.contactEmail == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityReconciliation.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaLiabilityReconciliation.contactEmail == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityReconciliation.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaLiabilityReconciliation.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaLiabilityReconciliation.expiryDate == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityReconciliation.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaLiabilityReconciliation.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-reconciliation.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(emeaLiabilityReconciliation.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${emeaLiabilityReconciliation.reconciliationNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-reconciliation.reconciliation-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaLiabilityReconciliation.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaLiabilityReconciliation.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${emeaLiabilityReconciliation.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-reconciliation.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reconciliationNo">Reconciliation no</label>
    <input type="text" id="reconciliationNo" name="reconciliationNo" value="${fn:escapeXml(emeaLiabilityReconciliation.reconciliationNo)}" />
    <span class="hint"><fmt:message key="hint.reconciliation-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(emeaLiabilityReconciliation.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaLiabilityReconciliation.liabilityRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityReconciliation.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaLiabilityReconciliation.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-reconciliation.line-count.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
