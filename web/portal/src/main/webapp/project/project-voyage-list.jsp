<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-voyage-list: project voyage when the vessel changes flag --%>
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
  <c:if test="${projectVoyage.projectRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-voyage.project-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(projectVoyage.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${projectVoyage.createdTs == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectVoyage.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectVoyage.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-voyage.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(projectVoyage.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(projectVoyage.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(projectVoyage.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${projectVoyage.vesselName == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectVoyage.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectVoyage.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-voyage.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(projectVoyage.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(projectVoyage.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(projectVoyage.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${projectVoyage.insuredName == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectVoyage.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectVoyage.insuredName == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectVoyage.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectVoyage.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-voyage.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectVoyage.lineCount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectVoyage.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectVoyage.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-voyage.project-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectVoyage.perilCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectVoyage.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(projectVoyage.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${projectVoyage.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-voyage.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${projectVoyage.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-voyage.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(projectVoyage.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${projectVoyage.projectRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectVoyage.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectVoyage.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-voyage.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(projectVoyage.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(projectVoyage.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${projectVoyage.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-voyage.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${projectVoyage.projectRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-voyage.project-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(projectVoyage.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(projectVoyage.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(projectVoyage.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${projectVoyage.voyageNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectVoyage.voyageNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectVoyage.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-voyage.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${projectVoyage.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-voyage.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectVoyage.lienFlag == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectVoyage.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectVoyage.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-voyage.approved-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
