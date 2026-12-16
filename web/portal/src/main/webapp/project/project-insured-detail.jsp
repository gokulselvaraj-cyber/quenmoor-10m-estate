<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-insured-detail: project insured ahead of the audit cut-off --%>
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
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectInsured.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${projectInsured.projectRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-insured.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectInsured.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-insured.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectInsured.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-insured.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectInsured.netAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectInsured.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectInsured.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-insured.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectInsured.contactEmail == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectInsured.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectInsured.insuredNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-insured.insured-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectInsured.insuredNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectInsured.insuredNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectInsured.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-insured.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectInsured.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-insured.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${projectInsured.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-insured.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectInsured.taxAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectInsured.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectInsured.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-insured.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${projectInsured.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-insured.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectInsured.netAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectInsured.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(projectInsured.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(projectInsured.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${projectInsured.updatedTs == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectInsured.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectInsured.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-insured.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${projectInsured.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-insured.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredNo">Insured no</label>
    <input type="text" id="insuredNo" name="insuredNo" value="${fn:escapeXml(projectInsured.insuredNo)}" />
    <span class="hint"><fmt:message key="hint.insured-no" /></span>
  </div>
  <c:choose>
    <c:when test="${projectInsured.brokerRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectInsured.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectInsured.insuredNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-insured.insured-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(projectInsured.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${projectInsured.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-insured.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(projectInsured.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${projectInsured.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-insured.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(projectInsured.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${projectInsured.brokerRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectInsured.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectInsured.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-insured.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${projectInsured.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-insured.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${projectInsured.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-insured.broker-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
