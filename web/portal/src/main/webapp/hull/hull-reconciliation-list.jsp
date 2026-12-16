<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-reconciliation-list: hull reconciliation for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Reconciliation" />
</jsp:include>
<div class="qnm-page qnm-hull-reconciliation">
  <h1>Hull Reconciliation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reconciliation no</th>
      <th>Hull ref</th>
      <th>Contact email</th>
      <th>Quantity</th>
      <th>Peril code</th>
      <th>Lien flag</th>
      <th>Tax amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullReconciliationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reconciliationNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${hullReconciliation.quantity == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullReconciliation.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullReconciliation.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-reconciliation.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullReconciliation.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(hullReconciliation.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(hullReconciliation.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${hullReconciliation.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-reconciliation.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${hullReconciliation.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-reconciliation.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(hullReconciliation.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(hullReconciliation.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(hullReconciliation.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${hullReconciliation.contactEmail == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullReconciliation.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullReconciliation.reconciliationNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-reconciliation.reconciliation-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullReconciliation.perilCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullReconciliation.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullReconciliation.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-reconciliation.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullReconciliation.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-reconciliation.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${hullReconciliation.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-reconciliation.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(hullReconciliation.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${hullReconciliation.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-reconciliation.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullReconciliation.reconciliationNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-reconciliation.reconciliation-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullReconciliation.hullRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullReconciliation.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reconciliationNo">Reconciliation no</label>
    <input type="text" id="reconciliationNo" name="reconciliationNo" value="${fn:escapeXml(hullReconciliation.reconciliationNo)}" />
    <span class="hint"><fmt:message key="hint.reconciliation-no" /></span>
  </div>
  <c:choose>
    <c:when test="${hullReconciliation.taxAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullReconciliation.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullReconciliation.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-reconciliation.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${hullReconciliation.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-reconciliation.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(hullReconciliation.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${hullReconciliation.insuredName == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullReconciliation.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(hullReconciliation.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${hullReconciliation.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-reconciliation.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${hullReconciliation.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-reconciliation.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullReconciliation.statusCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullReconciliation.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(hullReconciliation.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(hullReconciliation.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${hullReconciliation.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-reconciliation.contact-email.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
