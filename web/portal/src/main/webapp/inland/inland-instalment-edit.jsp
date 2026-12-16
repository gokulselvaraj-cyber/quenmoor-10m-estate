<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-instalment-edit: inland instalment so finance can reconcile --%>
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
    <c:when test="${inlandInstalment.ratePct == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInstalment.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandInstalment.instalmentNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInstalment.instalmentNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandInstalment.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-instalment.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInstalment.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-instalment.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInstalment.inlandRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-instalment.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInstalment.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-instalment.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(inlandInstalment.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${inlandInstalment.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-instalment.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandInstalment.insuredName == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInstalment.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandInstalment.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-instalment.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInstalment.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-instalment.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandInstalment.taxAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInstalment.taxAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
