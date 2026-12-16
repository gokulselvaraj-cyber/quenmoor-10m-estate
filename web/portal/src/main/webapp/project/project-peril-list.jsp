<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-peril-list: project peril when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Peril" />
</jsp:include>
<div class="qnm-page qnm-project-peril">
  <h1>Project Peril</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Peril no</th>
      <th>Project ref</th>
      <th>Settlement date</th>
      <th>Currency code</th>
      <th>Gross weight kg</th>
      <th>Vessel name</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectPerilList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.perilNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(projectPeril.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${projectPeril.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-peril.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectPeril.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-peril.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${projectPeril.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-peril.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectPeril.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-peril.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectPeril.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${projectPeril.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-peril.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(projectPeril.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${projectPeril.portOfLoading == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPeril.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectPeril.projectRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-peril.project-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(projectPeril.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(projectPeril.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(projectPeril.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${projectPeril.perilNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-peril.peril-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectPeril.vesselName == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPeril.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(projectPeril.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${projectPeril.createdTs == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPeril.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(projectPeril.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(projectPeril.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(projectPeril.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${projectPeril.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-peril.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(projectPeril.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${projectPeril.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-peril.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${projectPeril.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-peril.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectPeril.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-peril.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${projectPeril.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-peril.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${projectPeril.perilNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-peril.peril-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectPeril.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${projectPeril.projectRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPeril.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectPeril.grossWeightKg == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPeril.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectPeril.grossAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPeril.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(projectPeril.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
