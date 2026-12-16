<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-reinsurance-instalment-list: emea reinsurance instalment for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Reinsurance Instalment" />
</jsp:include>
<div class="qnm-page qnm-emea-reinsurance-instalment">
  <h1>Emea Reinsurance Instalment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Instalment no</th>
      <th>Reinsurance ref</th>
      <th>Deductible amount</th>
      <th>Insured name</th>
      <th>Surveyor ref</th>
      <th>Status code</th>
      <th>Tax amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaReinsuranceInstalmentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.instalmentNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaReinsuranceInstalment.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-instalment.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaReinsuranceInstalment.instalmentNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceInstalment.instalmentNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaReinsuranceInstalment.instalmentNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-instalment.instalment-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaReinsuranceInstalment.statusCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceInstalment.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaReinsuranceInstalment.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-instalment.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceInstalment.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-instalment.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceInstalment.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-instalment.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaReinsuranceInstalment.instalmentNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceInstalment.instalmentNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaReinsuranceInstalment.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-instalment.surveyor-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
