<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-marine-recovery-list: emea marine recovery so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Marine Recovery" />
</jsp:include>
<div class="qnm-page qnm-emea-marine-recovery">
  <h1>Emea Marine Recovery</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Recovery no</th>
      <th>Marine ref</th>
      <th>Sum insured</th>
      <th>Net amount</th>
      <th>Insured name</th>
      <th>Gross weight kg</th>
      <th>Surveyor ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaMarineRecoveryList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.recoveryNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(emeaMarineRecovery.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${emeaMarineRecovery.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-recovery.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineRecovery.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-recovery.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaMarineRecovery.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${emeaMarineRecovery.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-recovery.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineRecovery.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-recovery.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineRecovery.quantity gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-recovery.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineRecovery.marineRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-recovery.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineRecovery.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-recovery.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineRecovery.recoveryNo == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineRecovery.recoveryNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineRecovery.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-recovery.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineRecovery.contactEmail == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineRecovery.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineRecovery.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-recovery.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(emeaMarineRecovery.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaMarineRecovery.insuredName == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineRecovery.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaMarineRecovery.contactEmail == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineRecovery.contactEmail}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
