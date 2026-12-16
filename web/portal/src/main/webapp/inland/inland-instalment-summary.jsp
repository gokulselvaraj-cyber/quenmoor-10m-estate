<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-instalment-summary: inland instalment before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Instalment" />
</jsp:include>
<div class="qnm-page qnm-inland-instalment">
  <h1>Inland Instalment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Instalment no</th>
      <th>Inland ref</th>
      <th>Country code</th>
      <th>Sum insured</th>
      <th>Insured name</th>
      <th>Rate pct</th>
      <th>Tax amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandInstalmentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.instalmentNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${inlandInstalment.insuredName == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInstalment.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandInstalment.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-instalment.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInstalment.instalmentNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-instalment.instalment-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(inlandInstalment.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${inlandInstalment.instalmentNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-instalment.instalment-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInstalment.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-instalment.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInstalment.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-instalment.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInstalment.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-instalment.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandInstalment.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:if test="${inlandInstalment.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-instalment.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInstalment.instalmentNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-instalment.instalment-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandInstalment.ratePct == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInstalment.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandInstalment.inlandRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInstalment.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandInstalment.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-instalment.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(inlandInstalment.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${inlandInstalment.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-instalment.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandInstalment.taxAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInstalment.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="instalmentNo">Instalment no</label>
    <input type="text" id="instalmentNo" name="instalmentNo" value="${fn:escapeXml(inlandInstalment.instalmentNo)}" />
    <span class="hint"><fmt:message key="hint.instalment-no" /></span>
  </div>
  <c:if test="${inlandInstalment.instalmentNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-instalment.instalment-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInstalment.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-instalment.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInstalment.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-instalment.country-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
