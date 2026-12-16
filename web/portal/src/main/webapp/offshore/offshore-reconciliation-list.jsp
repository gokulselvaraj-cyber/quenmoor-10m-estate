<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-reconciliation-list: offshore reconciliation for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Reconciliation" />
</jsp:include>
<div class="qnm-page qnm-offshore-reconciliation">
  <h1>Offshore Reconciliation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reconciliation no</th>
      <th>Offshore ref</th>
      <th>Tax amount</th>
      <th>Peril code</th>
      <th>Net amount</th>
      <th>Surveyor ref</th>
      <th>Vessel name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreReconciliationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reconciliationNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${offshoreReconciliation.reconciliationNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreReconciliation.reconciliationNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreReconciliation.sumInsured == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreReconciliation.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreReconciliation.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-reconciliation.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreReconciliation.contactEmail == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreReconciliation.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(offshoreReconciliation.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(offshoreReconciliation.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreReconciliation.statusCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreReconciliation.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreReconciliation.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-reconciliation.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(offshoreReconciliation.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${offshoreReconciliation.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-reconciliation.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreReconciliation.quantity gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-reconciliation.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreReconciliation.vesselName == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreReconciliation.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreReconciliation.reconciliationNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-reconciliation.reconciliation-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreReconciliation.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-reconciliation.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreReconciliation.statusCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreReconciliation.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreReconciliation.sumInsured == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreReconciliation.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreReconciliation.reconciliationNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-reconciliation.reconciliation-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreReconciliation.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-reconciliation.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreReconciliation.reconciliationNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-reconciliation.reconciliation-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreReconciliation.offshoreRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-reconciliation.offshore-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(offshoreReconciliation.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreReconciliation.surveyorRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreReconciliation.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreReconciliation.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-reconciliation.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreReconciliation.sumInsured == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreReconciliation.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreReconciliation.taxAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreReconciliation.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreReconciliation.perilCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreReconciliation.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreReconciliation.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-reconciliation.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreReconciliation.taxAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreReconciliation.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreReconciliation.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-reconciliation.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(offshoreReconciliation.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <c:if test="${offshoreReconciliation.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-reconciliation.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(offshoreReconciliation.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
