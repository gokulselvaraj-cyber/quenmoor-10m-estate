<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-project-binder-list: emea project binder ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Project Binder" />
</jsp:include>
<div class="qnm-page qnm-emea-project-binder">
  <h1>Emea Project Binder</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Binder no</th>
      <th>Project ref</th>
      <th>Country code</th>
      <th>Rate pct</th>
      <th>Gross amount</th>
      <th>Peril code</th>
      <th>Gross weight kg</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaProjectBinderList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.binderNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaProjectBinder.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-binder.project-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(emeaProjectBinder.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectBinder.countryCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectBinder.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectBinder.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-binder.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaProjectBinder.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${emeaProjectBinder.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-binder.project-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectBinder.portOfDischarge == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectBinder.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(emeaProjectBinder.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(emeaProjectBinder.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(emeaProjectBinder.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${emeaProjectBinder.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-binder.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaProjectBinder.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectBinder.cargoClass == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectBinder.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectBinder.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-binder.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectBinder.projectRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-binder.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectBinder.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-binder.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectBinder.projectRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-binder.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectBinder.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-binder.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectBinder.grossWeightKg == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectBinder.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaProjectBinder.countryCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectBinder.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectBinder.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-binder.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectBinder.grossWeightKg == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectBinder.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectBinder.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-binder.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(emeaProjectBinder.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(emeaProjectBinder.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectBinder.portOfDischarge == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectBinder.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectBinder.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-binder.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectBinder.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-binder.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectBinder.projectRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-binder.project-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectBinder.ratePct == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectBinder.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectBinder.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-binder.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectBinder.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-binder.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectBinder.binderNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectBinder.binderNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectBinder.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-binder.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectBinder.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-binder.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectBinder.grossAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectBinder.grossAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
