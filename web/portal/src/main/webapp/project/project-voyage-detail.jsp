<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-voyage-detail: project voyage ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Voyage" />
</jsp:include>
<div class="qnm-page qnm-project-voyage">
  <h1>Project Voyage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Voyage no</th>
      <th>Project ref</th>
      <th>Created ts</th>
      <th>Line count</th>
      <th>Gross amount</th>
      <th>Sum insured</th>
      <th>Peril code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectVoyageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.voyageNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.perilCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${projectVoyage.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-voyage.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${projectVoyage.voyageNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-voyage.voyage-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectVoyage.lineCount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectVoyage.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectVoyage.voyageNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-voyage.voyage-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectVoyage.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-voyage.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(projectVoyage.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(projectVoyage.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageNo">Voyage no</label>
    <input type="text" id="voyageNo" name="voyageNo" value="${fn:escapeXml(projectVoyage.voyageNo)}" />
    <span class="hint"><fmt:message key="hint.voyage-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(projectVoyage.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${projectVoyage.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-voyage.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectVoyage.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(projectVoyage.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${projectVoyage.voyageNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectVoyage.voyageNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectVoyage.perilCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectVoyage.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectVoyage.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-voyage.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(projectVoyage.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(projectVoyage.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${projectVoyage.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-voyage.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectVoyage.lineCount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectVoyage.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(projectVoyage.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${projectVoyage.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-voyage.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${projectVoyage.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-voyage.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectVoyage.insuredName == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectVoyage.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectVoyage.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(projectVoyage.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectVoyage.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${projectVoyage.perilCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectVoyage.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectVoyage.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-voyage.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${projectVoyage.projectRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-voyage.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectVoyage.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-voyage.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${projectVoyage.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-voyage.project-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageNo">Voyage no</label>
    <input type="text" id="voyageNo" name="voyageNo" value="${fn:escapeXml(projectVoyage.voyageNo)}" />
    <span class="hint"><fmt:message key="hint.voyage-no" /></span>
  </div>
  <c:if test="${projectVoyage.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-voyage.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(projectVoyage.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${projectVoyage.voyageNo == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectVoyage.voyageNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectVoyage.voyageNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-voyage.voyage-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectVoyage.projectRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-voyage.project-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectVoyage.sumInsured == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectVoyage.sumInsured}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
