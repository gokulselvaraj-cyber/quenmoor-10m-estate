<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-insured-list: project insured for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Insured" />
</jsp:include>
<div class="qnm-page qnm-project-insured">
  <h1>Project Insured</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Insured no</th>
      <th>Project ref</th>
      <th>Port of discharge</th>
      <th>Tax amount</th>
      <th>Broker ref</th>
      <th>Net amount</th>
      <th>Updated ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectInsuredList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.insuredNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(projectInsured.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${projectInsured.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-insured.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${projectInsured.insuredNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-insured.insured-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectInsured.netAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectInsured.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectInsured.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-insured.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(projectInsured.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${projectInsured.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-insured.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectInsured.cargoClass == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectInsured.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(projectInsured.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${projectInsured.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-insured.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectInsured.netAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectInsured.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectInsured.netAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectInsured.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(projectInsured.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${projectInsured.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-insured.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectInsured.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${projectInsured.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-insured.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(projectInsured.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${projectInsured.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-insured.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${projectInsured.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-insured.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectInsured.cargoClass == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectInsured.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectInsured.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-insured.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectInsured.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-insured.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(projectInsured.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(projectInsured.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${projectInsured.cargoClass == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectInsured.cargoClass}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
